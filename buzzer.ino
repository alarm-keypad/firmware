/*
Alarm keypad buzzer handling.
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

byte pin_buzzer = 10;

#define BUZZER_STATE_IDLE 0x0
#define BUZZER_STATE_BEEP 0x1
#define BUZZER_STATE_SUCCESS 0x2
#define BUZZER_STATE_PENDING 0x4
int buzzer_state = BUZZER_STATE_IDLE;

unsigned long beep_start_time;

void init_buzzer()
{
  pinMode(pin_buzzer, OUTPUT);
  digitalWrite(pin_buzzer, LOW);
}

void beep()
{
  buzzer_state |= BUZZER_STATE_BEEP;
  beep_start_time = millis();
  digitalWrite(pin_buzzer, LOW);
}

void success_beep()
{
  buzzer_state |= BUZZER_STATE_SUCCESS;
  beep_start_time = millis();
  digitalWrite(pin_buzzer, LOW);
}

void pending_beep()
{
  buzzer_state |= BUZZER_STATE_PENDING;
  digitalWrite(pin_buzzer, HIGH);
}

void clear_beep()
{
  buzzer_state &= ~BUZZER_STATE_PENDING;
  digitalWrite(pin_buzzer, LOW);
}

void manage_buzzer()
{
  int elapsed;
  if (buzzer_state & BUZZER_STATE_SUCCESS) {
    elapsed = millis() - beep_start_time;
    if (elapsed > 50 && elapsed <= 75) {
      digitalWrite(pin_buzzer, HIGH);
    } else if (elapsed > 75 && elapsed <= 150) {
      digitalWrite(pin_buzzer, LOW);
    } else if (elapsed > 150 && elapsed <= 175) {
      digitalWrite(pin_buzzer, HIGH);
    } else if (elapsed > 175 && elapsed <= 250) {
      digitalWrite(pin_buzzer, LOW);
    } else if (elapsed > 250 && elapsed <= 275) {
      digitalWrite(pin_buzzer, HIGH);
    } else if (elapsed > 275 && elapsed <= 350) {
      digitalWrite(pin_buzzer, LOW);
    } else if (elapsed > 350) {
      buzzer_state &= ~BUZZER_STATE_SUCCESS;
    }
  } else if (buzzer_state & BUZZER_STATE_BEEP) {
    elapsed = millis() - beep_start_time;
    if (elapsed > 50 && elapsed <= 75) {
      digitalWrite(pin_buzzer, HIGH);
    } else if (elapsed > 75 && elapsed <= 2500) {
      digitalWrite(pin_buzzer, LOW);
    } else if (elapsed > 2000) {
      buzzer_state &= ~BUZZER_STATE_BEEP;
    }
  } else if (buzzer_state & BUZZER_STATE_PENDING) {
    digitalWrite(pin_buzzer, HIGH);
  }
}
