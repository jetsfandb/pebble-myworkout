#include <pebble.h>
#include "myworkout.h"
#include "workout.h"

// Persistent storage key
#define SETTINGS_KEY 1

static WorkoutSettings settings;

// Set default settings
static void prv_default_settings() {
  workout_init(&workout, "My Workout");
  workout_load(workout);
}

// Save settings to persistent storage
static void prv_save_settings() {
  persist_write_data(SETTINGS_KEY, &settings, sizeof(settings));
}

// Read settings from persistent storage
static void prv_load_settings() {
  // Set defaults first
  prv_default_settings();
  // Then override with any saved values
  persist_read_data(SETTINGS_KEY, &settings, sizeof(settings));
}


// AppMessage received handler
static void inbox_received_callback(DictionaryIterator *iterator, void *context) {
  Tuple* workout_tuple = dict_find(iterator, MESSAGE_KEY_WORKOUT);
  static char title[MAX_TITLE];
  static char exercise_list_size_str[4];
  
  title = workout_tuple->value->cstring;
  int exercise_list_size = workout_tuple->
  if(workout_settings.title) {
    snprintf(title, sizeof(title, "%s", ))
  }
  //TODO: Parse settings data and set settings struct accordingly
  // Check for weather data
//   Tuple *temp_tuple = dict_find(iterator, MESSAGE_KEY_TEMPERATURE);
//   Tuple *conditions_tuple = dict_find(iterator, MESSAGE_KEY_CONDITIONS);

//   if (temp_tuple && conditions_tuple) {
//     static char temperature_buffer[8];
//     static char conditions_buffer[32];
//     static char weather_layer_buffer[32];

//     int temp_value = (int)temp_tuple->value->int32;

//     // Convert to Fahrenheit if setting is enabled
//     if (settings.TemperatureUnit) {
//       temp_value = (temp_value * 9 / 5) + 32;
//       snprintf(temperature_buffer, sizeof(temperature_buffer), "%d°F", temp_value);
//     } else {
//       snprintf(temperature_buffer, sizeof(temperature_buffer), "%d°C", temp_value);
//     }

//     snprintf(conditions_buffer, sizeof(conditions_buffer), "%s", conditions_tuple->value->cstring);
//     snprintf(weather_layer_buffer, sizeof(weather_layer_buffer), "%s %s", temperature_buffer, conditions_buffer);
//     text_layer_set_text(s_weather_layer, weather_layer_buffer);
//   }

//   // Check for Clay settings data
//   Tuple *bg_color_t = dict_find(iterator, MESSAGE_KEY_BackgroundColor);
//   if (bg_color_t) {
//     settings.BackgroundColor = GColorFromHEX(bg_color_t->value->int32);
//   }

//   Tuple *text_color_t = dict_find(iterator, MESSAGE_KEY_TextColor);
//   if (text_color_t) {
//     settings.TextColor = GColorFromHEX(text_color_t->value->int32);
//   }

//   Tuple *temp_unit_t = dict_find(iterator, MESSAGE_KEY_TemperatureUnit);
//   if (temp_unit_t) {
//     settings.TemperatureUnit = temp_unit_t->value->int32 == 1;
//   }

//   Tuple *show_date_t = dict_find(iterator, MESSAGE_KEY_ShowDate);
//   if (show_date_t) {
//     settings.ShowDate = show_date_t->value->int32 == 1;
//   }

//   // Save and apply if any settings were changed
//   if (bg_color_t || text_color_t || temp_unit_t || show_date_t) {
//     prv_save_settings();
//     prv_update_display();

//     // Refetch weather if the temperature unit changed so the display updates
//     if (temp_unit_t) {
//       DictionaryIterator *iter;
//       app_message_outbox_begin(&iter);
//       dict_write_uint8(iter, MESSAGE_KEY_REQUEST_WEATHER, 1);
//       app_message_outbox_send();
//     }
//   }
}

static void inbox_dropped_callback(AppMessageResult reason, void *context) {
  APP_LOG(APP_LOG_LEVEL_ERROR, "Message dropped!");
}

static void outbox_failed_callback(DictionaryIterator *iterator, AppMessageResult reason, void *context) {
  APP_LOG(APP_LOG_LEVEL_ERROR, "Outbox send failed!");
}

static void outbox_sent_callback(DictionaryIterator *iterator, void *context) {
  APP_LOG(APP_LOG_LEVEL_INFO, "Outbox send success!");
}

static void init() {
  // Load settings before creating UI
  prv_load_settings();

  // Register AppMessage callbacks
  app_message_register_inbox_received(inbox_received_callback);
  app_message_register_inbox_dropped(inbox_dropped_callback);
  app_message_register_outbox_failed(outbox_failed_callback);
  app_message_register_outbox_sent(outbox_sent_callback);

  // Open AppMessage
  const int inbox_size = 256;
  const int outbox_size = 256;
  app_message_open(inbox_size, outbox_size);
  
  myworkout_init();
}

static void deinit() {
  myworkout_deinit();
}

int main(void) {
  init();
  app_event_loop();
  deinit();
}
