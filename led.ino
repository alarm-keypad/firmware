/*
Alarm keypad LED handling.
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

byte pin_led_1 = 11;  // armed
byte pin_led_2 = 12;  // disarmed

#define LED_STATE_IDLE 0x0
#define LED_STATE_ARMED 0x1
#define LED_STATE_DISARMED 0x2
#define LED_STATE_PENDING 0x4
int led_state = LED_STATE_IDLE;

unsigned long led_start_time = 0;

void init_led()
{
  pinMode(pin_led_1, OUTPUT);
  pinMode(pin_led_2, OUTPUT);
  led_disarmed();
}

void led_disarmed()
{
  led_state = LED_STATE_DISARMED;
  led_start_time = millis();
  digitalWrite(pin_led_2, LOW);
  digitalWrite(pin_led_1, HIGH);
}

void led_armed()
{
  led_state = LED_STATE_ARMED;
  digitalWrite(pin_led_1, LOW);
  digitalWrite(pin_led_2, HIGH);
}

void led_pending()
{
  led_state = LED_STATE_PENDING;
  led_start_time = millis();
  digitalWrite(pin_led_1, LOW);
  digitalWrite(pin_led_2, HIGH);
}

void manage_led()
{
  int elapsed;
  if (led_state & LED_STATE_PENDING) {
    elapsed = millis() - led_start_time;
    if (elapsed > 100 && elapsed <= 200) {
      digitalWrite(pin_led_2, LOW);
      digitalWrite(pin_led_1, HIGH);
    } else if (elapsed > 200) {
      digitalWrite(pin_led_1, LOW);
      digitalWrite(pin_led_2, HIGH);
      led_start_time = millis();
    }
  } else if (led_state & LED_STATE_ARMED) {
    elapsed = millis() - led_start_time;
    if (elapsed > 50 && elapsed <= 500) {
      digitalWrite(pin_led_1, HIGH);
    } else if (elapsed > 1000) {
      digitalWrite(pin_led_1, LOW);
      led_start_time = millis();
    }
  } else if (led_state & LED_STATE_DISARMED) {
    elapsed = millis() - led_start_time;
    if (elapsed > 50 && elapsed <= 2000) {
      digitalWrite(pin_led_2, HIGH);
    } else if (elapsed > 2000) {
      digitalWrite(pin_led_2, LOW);
      led_start_time = millis();
    }
  }
}
