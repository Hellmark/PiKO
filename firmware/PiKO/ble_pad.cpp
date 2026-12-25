// Bluetooth LE gamepad (see ble_pad.h).
//
// Uses BTstack directly, not the core's JoystickBLE library: that one allocates memory for every
// report without freeing it, waits in a busy loop for each send, and its GATT database carries
// keyboard and mouse reports too. Here the database holds only the gamepad: GAP, battery,
// device information and a HID service with one input report. BTstack's hids_device finds the
// report characteristics in it by their UUIDs.
//
// Pairing is "just works" (no code to type) with bonding, so a host reconnects by itself later.
#include <Arduino.h>
#include <_needsbt.h>
#include <BluetoothLock.h>
#include <btstack.h>
#include <ble/gatt-service/hids_device.h>
#include <ble/gatt-service/battery_service_server.h>
#include <ble/gatt-service/device_information_service_server.h>
#include "ble_pad.h"
#include "config.h"

// The report map: gamepad, report ID 1, 16 buttons + hat (see padBleReport()).
static const uint8_t REPORT_MAP[] = {
  0x05, 0x01,        // Usage Page (Generic Desktop)
  0x09, 0x05,        // Usage (Game Pad)
  0xA1, 0x01,        // Collection (Application)
  0x85, 0x01,        //   Report ID (1)
  0x15, 0x00,        //   Logical Minimum (0)
  0x25, 0x01,        //   Logical Maximum (1)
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
  0x81, 0x01,        //   Input (Const): 4 bits padding
  0xC0,              // End Collection
};

static const uint16_t APPEARANCE_GAMEPAD = 0x03C4;

static uint8_t advData[] = {
  2, BLUETOOTH_DATA_TYPE_FLAGS, 0x06,                                  // LE only, discoverable
  3, BLUETOOTH_DATA_TYPE_APPEARANCE, APPEARANCE_GAMEPAD & 0xFF, APPEARANCE_GAMEPAD >> 8,
  3, BLUETOOTH_DATA_TYPE_COMPLETE_LIST_OF_16_BIT_SERVICE_CLASS_UUIDS,
     ORG_BLUETOOTH_SERVICE_HUMAN_INTERFACE_DEVICE & 0xFF, ORG_BLUETOOTH_SERVICE_HUMAN_INTERFACE_DEVICE >> 8,
  5, BLUETOOTH_DATA_TYPE_COMPLETE_LOCAL_NAME, 'P', 'i', 'K', 'O',
};
static_assert(sizeof(PIKO_NAME) - 1 == 4, "advertised name above is PIKO_NAME");

static bool started = false;
static hci_con_handle_t con = HCI_CON_HANDLE_INVALID;
static bool notifying = false;    // the host has switched on input reports
static bool waiting = false;      // a send slot has been asked for
static uint8_t latest[BLE_REPORT_LEN] = {0, 0, 8};
static uint8_t sending[BLE_REPORT_LEN];
static hids_device_report_t reportStorage[1];
static btstack_packet_callback_registration_t hciEvents, smEvents;

static void askToSend() {
  if (con != HCI_CON_HANDLE_INVALID && notifying && !waiting) {
    waiting = true;
    hids_device_request_can_send_now_event(con);
  }
}

static void onEvent(uint8_t type, uint16_t, uint8_t *packet, uint16_t) {
  if (type != HCI_EVENT_PACKET) return;
  switch (hci_event_packet_get_type(packet)) {
    case HCI_EVENT_DISCONNECTION_COMPLETE:
      con = HCI_CON_HANDLE_INVALID;
      notifying = waiting = false;
      break;                                     // BTstack advertises again by itself
    case SM_EVENT_JUST_WORKS_REQUEST:
      sm_just_works_confirm(sm_event_just_works_request_get_handle(packet));
      break;
    case SM_EVENT_NUMERIC_COMPARISON_REQUEST:      // no screen to show a number on: accept
      sm_numeric_comparison_confirm(sm_event_numeric_comparison_request_get_handle(packet));
      break;
    case HCI_EVENT_HIDS_META:
      switch (hci_event_hids_meta_get_subevent_code(packet)) {
        case HIDS_SUBEVENT_INPUT_REPORT_ENABLE:
          con = hids_subevent_input_report_enable_get_con_handle(packet);
          notifying = hids_subevent_input_report_enable_get_enable(packet) != 0;
          // ask for a 7.5-15 ms connection interval: each one is a chance to send a report
          gap_request_connection_parameter_update(con, 6, 12, 0, 300);
          askToSend();                           // the current state, right away
          break;
        case HIDS_SUBEVENT_CAN_SEND_NOW:
          waiting = false;
          memcpy(sending, latest, sizeof(sending));
          hids_device_send_input_report(con, sending, sizeof(sending));
          break;
      }
      break;
  }
}

void blePadBegin() {
  if (started) return;
  BluetoothLock lock;
  started = true;

  l2cap_init();
  sm_init();
  sm_set_io_capabilities(IO_CAPABILITY_NO_INPUT_NO_OUTPUT);
  sm_set_authentication_requirements(SM_AUTHREQ_SECURE_CONNECTION | SM_AUTHREQ_BONDING);

  static uint8_t appearance[2] = {APPEARANCE_GAMEPAD & 0xFF, APPEARANCE_GAMEPAD >> 8};
  static uint8_t hidInfo[4] = {0x11, 0x01, 0x00, 0x02};   // HID 1.11, no country, normally connectable
  static uint8_t reportRef[2] = {1, 1};                    // report ID 1, input

  att_db_util_init();
  att_db_util_add_service_uuid16(ORG_BLUETOOTH_SERVICE_GENERIC_ACCESS);
  att_db_util_add_characteristic_uuid16(ORG_BLUETOOTH_CHARACTERISTIC_GAP_DEVICE_NAME, ATT_PROPERTY_READ,
                                        ATT_SECURITY_NONE, ATT_SECURITY_NONE,
                                        (uint8_t *)PIKO_NAME, sizeof(PIKO_NAME) - 1);
  att_db_util_add_characteristic_uuid16(ORG_BLUETOOTH_CHARACTERISTIC_GAP_APPEARANCE, ATT_PROPERTY_READ,
                                        ATT_SECURITY_NONE, ATT_SECURITY_NONE, appearance, 2);

  att_db_util_add_service_uuid16(ORG_BLUETOOTH_SERVICE_BATTERY_SERVICE);
  att_db_util_add_characteristic_uuid16(ORG_BLUETOOTH_CHARACTERISTIC_BATTERY_LEVEL,
                                        ATT_PROPERTY_READ | ATT_PROPERTY_NOTIFY | ATT_PROPERTY_DYNAMIC,
                                        ATT_SECURITY_NONE, ATT_SECURITY_NONE, nullptr, 0);

  att_db_util_add_service_uuid16(ORG_BLUETOOTH_SERVICE_DEVICE_INFORMATION);
  att_db_util_add_characteristic_uuid16(ORG_BLUETOOTH_CHARACTERISTIC_MANUFACTURER_NAME_STRING,
                                        ATT_PROPERTY_READ | ATT_PROPERTY_DYNAMIC,
                                        ATT_SECURITY_NONE, ATT_SECURITY_NONE, nullptr, 0);
  att_db_util_add_characteristic_uuid16(ORG_BLUETOOTH_CHARACTERISTIC_MODEL_NUMBER_STRING,
                                        ATT_PROPERTY_READ | ATT_PROPERTY_DYNAMIC,
                                        ATT_SECURITY_NONE, ATT_SECURITY_NONE, nullptr, 0);

  att_db_util_add_service_uuid16(ORG_BLUETOOTH_SERVICE_HUMAN_INTERFACE_DEVICE);
  att_db_util_add_characteristic_uuid16(ORG_BLUETOOTH_CHARACTERISTIC_PROTOCOL_MODE,
                                        ATT_PROPERTY_READ | ATT_PROPERTY_WRITE_WITHOUT_RESPONSE | ATT_PROPERTY_DYNAMIC,
                                        ATT_SECURITY_NONE, ATT_SECURITY_NONE, nullptr, 0);
  att_db_util_add_characteristic_uuid16(ORG_BLUETOOTH_CHARACTERISTIC_REPORT,
                                        ATT_PROPERTY_READ | ATT_PROPERTY_WRITE | ATT_PROPERTY_NOTIFY | ATT_PROPERTY_DYNAMIC,
                                        ATT_SECURITY_ENCRYPTED, ATT_SECURITY_ENCRYPTED, nullptr, 0);
  att_db_util_add_descriptor_uuid16(ORG_BLUETOOTH_DESCRIPTOR_REPORT_REFERENCE, ATT_PROPERTY_READ,
                                    ATT_SECURITY_NONE, ATT_SECURITY_NONE, reportRef, sizeof(reportRef));
  att_db_util_add_characteristic_uuid16(ORG_BLUETOOTH_CHARACTERISTIC_REPORT_MAP,
                                        ATT_PROPERTY_READ | ATT_PROPERTY_DYNAMIC,
                                        ATT_SECURITY_NONE, ATT_SECURITY_NONE, nullptr, 0);
  att_db_util_add_characteristic_uuid16(ORG_BLUETOOTH_CHARACTERISTIC_HID_INFORMATION, ATT_PROPERTY_READ,
                                        ATT_SECURITY_NONE, ATT_SECURITY_NONE, hidInfo, sizeof(hidInfo));
  att_db_util_add_characteristic_uuid16(ORG_BLUETOOTH_CHARACTERISTIC_HID_CONTROL_POINT,
                                        ATT_PROPERTY_WRITE_WITHOUT_RESPONSE | ATT_PROPERTY_DYNAMIC,
                                        ATT_SECURITY_NONE, ATT_SECURITY_NONE, nullptr, 0);

  att_server_init(att_db_util_get_address(), nullptr, nullptr);
  battery_service_server_init(100);            // USB powered: always "full"
  device_information_service_server_init();
  device_information_service_server_set_manufacturer_name(PIKO_MAKER);
  device_information_service_server_set_model_number(PIKO_NAME " Arcade Stick");
  hids_device_init_with_storage(0, REPORT_MAP, sizeof(REPORT_MAP), 1, reportStorage);

  hciEvents.callback = onEvent;
  hci_add_event_handler(&hciEvents);
  smEvents.callback = onEvent;
  sm_add_event_handler(&smEvents);
  hids_device_register_packet_handler(onEvent);

  bd_addr_t none = {0};
  gap_advertisements_set_params(0x0030, 0x0030, 0, 0, none, 0x07, 0x00);   // every 30 ms
  gap_advertisements_set_data(sizeof(advData), advData);
  gap_advertisements_enable(1);

  hci_power_control(HCI_POWER_ON);
}

bool blePadStarted() {
  return started;
}

bool blePadConnected() {
  return started && con != HCI_CON_HANDLE_INVALID && notifying;
}

void blePadSend(PadState s) {
  if (!started) return;
  BluetoothLock lock;
  padBleReport(s, latest);
  askToSend();
}
