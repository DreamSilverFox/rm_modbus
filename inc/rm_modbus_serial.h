/**
 * @file rm_modbus_serial.h
 * @author DreamFox (foxofdream@hotmail.com)
 * @version V1.0.0
 * @date 2026-02-10
 * @brief MODBUS 串行链路
 */
#ifndef __RM_MODBUS_SERIAL_H
#define __RM_MODBUS_SERIAL_H

#include "rm_modbus.h"

namespace rm {

class ModbusSerial : public Modbus {
  protected:
    static constexpr uint8_t SER_CRC_LEN = 2;                                     /*!< CRC 长度 (CRC16) */
    static constexpr uint8_t SER_PDU_MAX = ADU_LEN_MAX - SLAVE_LEN - SER_CRC_LEN; /*!< 串行链路 PDU 最大长度 */

  public:
    // ModbusSerial(Stream &stream, uint8_t slave = 1);
    // ModbusSerial(Stream &stream, uint8_t slave, uint16_t baudrate);
    // ModbusSerial()
};

} // namespace rm

#endif // __RM_MODBUS_SERIAL_H