// USB controller modes (see usb_pad.h).
//
// The core starts USB before setup() with a serial port only. usbPadBegin() disconnects, throws
// that configuration away and builds one with just the controller interface, then reconnects,
// so the host enumerates a plain gamepad (the Switch won't take a device with a serial port).
//
// Switch mode is the HORI Pokken Tournament pad's descriptor and IDs: the Switch accepts that as a
// wired controller, and Windows, Linux and macOS treat it as a standard HID gamepad.
// XInput mode is the wired Xbox 360 controller's vendor interface and IDs, which Windows' built-in
// driver (and Linux's xpad) only bind to by those IDs. TinyUSB has no class for it, so this file
// carries a small one, plugged in through usbd_app_driver_get_cb().
#include <Arduino.h>
#include <Adafruit_TinyUSB.h>
#include "device/usbd_pvt.h"
#include "usb_pad.h"
#include "config.h"

static UsbMode usbMode = USB_SWITCH;

// ------------------------------------------------------------------ Switch / HID
static const uint8_t SWITCH_REPORT_DESC[] = {
  0x05, 0x01,        // Usage Page (Generic Desktop)
  0x09, 0x05,        // Usage (Game Pad)
  0xA1, 0x01,        // Collection (Application)
  0x15, 0x00,        //   Logical Minimum (0)
  0x25, 0x01,        //   Logical Maximum (1)
  0x35, 0x00,        //   Physical Minimum (0)
  0x45, 0x01,        //   Physical Maximum (1)
  0x75, 0x01,        //   Report Size (1)
  0x95, 0x10,        //   Report Count (16)
  0x05, 0x09,        //   Usage Page (Button)
  0x19, 0x01,        //   Usage Minimum (1)
  0x29, 0x10,        //   Usage Maximum (16)
  0x81, 0x02,        //   Input (Data, Var, Abs)
  0x05, 0x01,        //   Usage Page (Generic Desktop)
  0x25, 0x07,        //   Logical Maximum (7)
  0x46, 0x3B, 0x01,  //   Physical Maximum (315)
  0x75, 0x04,        //   Report Size (4)
  0x95, 0x01,        //   Report Count (1)
  0x65, 0x14,        //   Unit (degrees)
  0x09, 0x39,        //   Usage (Hat Switch)
  0x81, 0x42,        //   Input (Data, Var, Abs, Null State)
  0x65, 0x00,        //   Unit (None)
  0x95, 0x01,        //   Report Count (1)
  0x81, 0x01,        //   Input (Const): 4 bits padding
  0x26, 0xFF, 0x00,  //   Logical Maximum (255)
  0x46, 0xFF, 0x00,  //   Physical Maximum (255)
  0x09, 0x30,        //   Usage (X)
  0x09, 0x31,        //   Usage (Y)
  0x09, 0x32,        //   Usage (Z)
  0x09, 0x35,        //   Usage (Rz)
  0x75, 0x08,        //   Report Size (8)
  0x95, 0x04,        //   Report Count (4)
  0x81, 0x02,        //   Input (Data, Var, Abs)
  0x06, 0x00, 0xFF,  //   Usage Page (Vendor 0xFF00)
  0x09, 0x20,        //   Usage (0x20)
  0x95, 0x01,        //   Report Count (1)
  0x81, 0x02,        //   Input (Data, Var, Abs)
  0x0A, 0x21, 0x26,  //   Usage (0x2621)
  0x95, 0x08,        //   Report Count (8)
  0x91, 0x02,        //   Output (Data, Var, Abs)
  0xC0,              // End Collection
};

static Adafruit_USBD_HID switchHid(SWITCH_REPORT_DESC, sizeof(SWITCH_REPORT_DESC),
                                   HID_ITF_PROTOCOL_NONE, 1, true);

// ------------------------------------------------------------------ XInput
static uint8_t xItf = 0xFF;          // our interface number
static uint8_t xEpIn = 0, xEpOut = 0;
static uint8_t xOut[32];             // rumble/LED commands from the host: read and ignored
static uint8_t xIn[XINPUT_REPORT_LEN];

enum { XINPUT_DESC_LEN = 9 + 17 + 7 + 7 };

class XInputInterface : public Adafruit_USBD_Interface {
public:
  uint16_t getInterfaceDescriptor(uint8_t, uint8_t *buf, uint16_t bufsize) override {
    if (!buf) return XINPUT_DESC_LEN;
    if (bufsize < XINPUT_DESC_LEN) return 0;
    xItf   = TinyUSBDevice.allocInterface(1);
    xEpIn  = TinyUSBDevice.allocEndpoint(TUSB_DIR_IN);
    xEpOut = TinyUSBDevice.allocEndpoint(TUSB_DIR_OUT);
    const uint8_t d[XINPUT_DESC_LEN] = {
      // interface: vendor class, subclass 0x5D, protocol 0x01 (the gamepad interface)
      9, TUSB_DESC_INTERFACE, xItf, 0, 2, 0xFF, 0x5D, 0x01, 0,
      // the controller's unnamed class descriptor, as a wired 360 pad sends it
      0x11, 0x21, 0x00, 0x01, 0x01, 0x25, xEpIn, 0x14, 0x00, 0x00, 0x00, 0x00, 0x13, xEpOut, 0x08, 0x00, 0x00,
      // interrupt IN, 32 bytes, every 1 ms
      7, TUSB_DESC_ENDPOINT, xEpIn, TUSB_XFER_INTERRUPT, 32, 0, 1,
      // interrupt OUT, 32 bytes, every 8 ms
      7, TUSB_DESC_ENDPOINT, xEpOut, TUSB_XFER_INTERRUPT, 32, 0, 8,
    };
    memcpy(buf, d, sizeof(d));
    return sizeof(d);
  }
};
static XInputInterface xinput;

static void xi_init(void) {}
static bool xi_deinit(void) { return true; }
static void xi_reset(uint8_t) {}

static uint16_t xi_open(uint8_t rhport, tusb_desc_interface_t const *itf, uint16_t max_len) {
  TU_VERIFY(usbMode == USB_XINPUT && itf->bInterfaceClass == 0xFF && itf->bInterfaceSubClass == 0x5D &&
            itf->bInterfaceProtocol == 0x01, 0);
  const uint8_t *start = (const uint8_t *)itf, *end = start + max_len;
  const uint8_t *p = tu_desc_next(start);
  uint8_t opened = 0;
  while (p < end && p[0] && tu_desc_type(p) != TUSB_DESC_INTERFACE) {
    if (tu_desc_type(p) == TUSB_DESC_ENDPOINT) {
      TU_VERIFY(usbd_edpt_open(rhport, (tusb_desc_endpoint_t const *)p), 0);
      opened++;
    }
    p = tu_desc_next(p);
  }
  TU_VERIFY(opened == 2, 0);
  usbd_edpt_xfer(rhport, xEpOut, xOut, sizeof(xOut), false);
  return (uint16_t)(p - start);
}

static bool xi_control(uint8_t, uint8_t, tusb_control_request_t const *) {
  return false;                      // no class or vendor requests are needed; stall them
}

static bool xi_xfer(uint8_t rhport, uint8_t ep_addr, xfer_result_t, uint32_t) {
  if (ep_addr == xEpOut) usbd_edpt_xfer(rhport, xEpOut, xOut, sizeof(xOut), false);
  return true;
}

static const usbd_class_driver_t xinputDriver = {
  .name            = "XInput",
  .init            = xi_init,
  .deinit          = xi_deinit,
  .reset           = xi_reset,
  .open            = xi_open,
  .control_xfer_cb = xi_control,
  .xfer_cb         = xi_xfer,
  .xfer_isr        = NULL,
  .sof             = NULL,
};

extern "C" usbd_class_driver_t const *usbd_app_driver_get_cb(uint8_t *driver_count) {
  *driver_count = 1;
  return &xinputDriver;
}

static bool xinputSend(PadState s) {
  if (!tud_ready() || xItf == 0xFF) return false;
  if (!usbd_edpt_claim(0, xEpIn)) return false;     // last report still on its way
  padXInputReport(s, xIn);
  bool ok = usbd_edpt_xfer(0, xEpIn, xIn, sizeof(xIn), false);
  if (!ok) usbd_edpt_release(0, xEpIn);
  return ok;
}

// ------------------------------------------------------------------ common
void usbPadBegin(UsbMode mode) {
  usbMode = mode;
  TinyUSBDevice.detach();
  TinyUSBDevice.clearConfiguration();          // drops the serial port
  TinyUSBDevice.setManufacturerDescriptor(PIKO_MAKER);
  TinyUSBDevice.setProductDescriptor(PIKO_NAME " Arcade Stick");
  if (mode == USB_XINPUT) {
    TinyUSBDevice.setID(0x045E, 0x028E);       // Microsoft Xbox 360 wired controller
    TinyUSBDevice.setDeviceVersion(0x0114);
    TinyUSBDevice.addInterface(xinput);
  } else {
    TinyUSBDevice.setID(0x0F0D, 0x0092);       // HORI Pokken Tournament pad
    TinyUSBDevice.setDeviceVersion(0x0100);
    switchHid.begin();
  }
  delay(20);                                   // long enough for the host to see the unplug
  TinyUSBDevice.attach();
}

bool usbPadMounted() {
  return TinyUSBDevice.mounted();
}

bool usbPadSend(PadState s) {
  if (usbMode == USB_XINPUT) return xinputSend(s);
  if (!switchHid.ready()) return false;
  uint8_t r[SWITCH_REPORT_LEN];
  padSwitchReport(s, r);
  return switchHid.sendReport(0, r, sizeof(r));
}
