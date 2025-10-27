/*
Alarm keypad main file.
Copyright (C) 2023-2025 Mathieu ABATI <mathieu.abati@gmail.com>

This program is free software; you can redistribute it and/or
modify it under the terms of the GNU General Public License
as published by the Free Software Foundation; either version 2
of the License, or (at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program; if not, write to the Free Software
Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA  02110-1301, USA.
*/

#include <Keypad.h>

#define STATE_ARMED 1
#define STATE_DISARMED 2
#define STATE_PENDING 3
#define STATE_ARMING 4
int state = STATE_DISARMED;

const int ROW_NUM = 4;
const int COLUMN_NUM = 4;
char keys[ROW_NUM][COLUMN_NUM] = {
  {'1','2','3', 'A'},
  {'4','5','6', 'B'},
  {'7','8','9', 'C'},
  {'*','0','#', 'D'}
};

// Membrane matrix 4x4
//byte pin_rows[ROW_NUM] = {9, 8, 7, 6};
//byte pin_columns[COLUMN_NUM] = {5, 4, 3, 2};

// Tru Components 4x4
byte pin_rows[ROW_NUM] = {8, 3, 4, 6};
byte pin_columns[COLUMN_NUM] = {7, 9, 5, 2};

Keypad keypad = Keypad(makeKeymap(keys), pin_rows, pin_columns, ROW_NUM, COLUMN_NUM);

String password = "";
unsigned long last_keypress_time;

String command = "";

void setup()
{
  Serial.begin(9600);
  init_buzzer();
  init_led();
  Serial.println("ready");
}

void submit_password()
{
  if (password != "") {
    Serial.println("password:" + password);
    password = "";
  }
}

void handle_command()
{
  if (command == "state:armed") {
    Serial.println(command);
    state = STATE_ARMED;
    clear_beep();
    success_beep();
    led_armed();
  } else if (command == "state:disarmed") {
    Serial.println(command);
    state = STATE_DISARMED;
    clear_beep();
    success_beep();
    led_disarmed();
  } else if (command == "state:arming") {
    Serial.println(command);
    state = STATE_ARMING;
    pending_beep();
    led_pending();
  } else if (command == "state:pending") {
    Serial.println(command);
    state = STATE_PENDING;
    pending_beep();
    led_pending();
  }
  command = "";
}

void loop()
{
  char key = keypad.getKey();
  if (key) {
    Serial.println("keypress:" + String(key));
    last_keypress_time = millis();
    password = password + key;
    beep();
  }

  if  (millis() - last_keypress_time > 2000) {
    submit_password();
  }

  if (Serial.available()) {
    int b = Serial.read();
    command = command + (char)b;
    if (b == '\n') {
      command[command.length() - 1] = '\0';
      handle_command();
    }
  }
  manage_buzzer();
  manage_led();
}
