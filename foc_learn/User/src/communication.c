#include "communication.h"

void Parse_Message(uint8_t *p_data, uint16_t len)
{
  if (p_data[0] == 0xAA && p_data[1] == 0x55)
  {
    ufoc.led_state = p_data[2];
  }
}
