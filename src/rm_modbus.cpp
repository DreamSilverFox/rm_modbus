/**
 * @file rm_modbus.cpp
 * @author DreamFox (foxofdream@hotmail.com)
 * @version V1.0.0
 * @date 2026-02-10
 * @brief RM MODBUS
 */
#include "rm_modbus.h"
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>

using namespace rm;

void Modbus::uidUpdate() { _uid += 1; }

void Modbus::toASCII(std::span<uint16_t> frame) {
    /**
     * +--------+-------+-------+---------------+-------+------------+
     * |  起始  |  地址 |  功能 |      数据     |  LRC  |    结束    |
     * +========+=======+=======+===============+=======+============+
     * | 1字符: | 2字符 | 2字符 | 0 ~ 2x252字符 | 2字符 | 2字符CR,LF |
     * +--------+-------+-------+---------------+-------+------------+
     */
    memcpy(cache.data(), frame.data(), frame.size() - SER_RC_LEN);
    frame[0] = ':';
    for(size_t i = 0; i < frame.size(); i++) { u16ToAscii(cache[i], frame.data() + i * 2); }
    // TODO: 计算 LRC
}

void Modbus::toRTU(std::span<uint16_t> frame) {
    /**
     * +----------+--------+-------------+-----------------+
     * | 从站地址 | 功能码 |     数据    |       CRC       |
     * +==========+========+=============+=================+
     * |   1字节  |  1字节 | 0 ~ 252字节 |      2字节      |
     * |          |        |             | 低字节 | 高字节 |
     * +----------+--------+-------------+-----------------+
     */
}

void Modbus::u16ToAscii(uint16_t val, uint16_t *buf) {
    buf[0] = ((val >> 8) & 0xFF) + '0';
    buf[1] = (val & 0xFF) + '0';
}

Modbus::Error Modbus::setSlave(uint8_t slave) {
    if(slave < SLAVE_MIN || slave > SLAVE_MAX) { return Error::SLAVE_RANGE; }
    _slave = slave;
    uidUpdate(); // 更新 UID
    return Error::NONE;
}

uint16_t Modbus::getFrame(const uint8_t *frame, uint16_t &len) {
    frame = _req_buf.data();
    len = _req_len;
    return _uid;
}

bool Modbus::modeTurn(MB_PDU_TYPE pdu_type, MB_MODE new_mode) {
    frame_t &frame = _req_buf;      // 帧
    uint16_t &frame_len = _req_len; // 帧长度
    MB_MODE old_mode = _req_mode;   // 帧模式

    /* 帧信息获取 */
    if(pdu_type == MB_PDU_TYPE::REQ) /* 请求帧 */ {
        if(new_mode == _req_mode) { return true; }
    } else if(pdu_type == MB_PDU_TYPE::RSP) /* 响应帧 */ {
        if(new_mode == _rsp_mode) { return true; }
        frame = _rsp_buf;
        frame_len = _rsp_len;
        old_mode = _rsp_mode;
    } else {
        return false; // 不支持
    }

    if(old_mode == MB_MODE::TCP) /* TCP -> SER */ {
        memcpy(_mbap.data(), frame.data(), MBAP_LEN); // 备份 MBAP 头
    }

    // if(old_mode_is_tcp) {
    //     memcpy(_mbap.data(), frame.data(), MBAP_LEN); // 备份 MBAP 头
    //     memmove(frame.data(), frame.data() + MBAP_UID,
    //             frame_len - MBAP_LEN - SER_RC_LEN + SLAVE_LEN); // 移动(包含单元标识符)
    //     frame_len -= MBAP_LEN + SER_RC_LEN;
    //     // TODO: 添加校验方式
    // } else {
    //     memmove(frame.data() + MBAP_LEN, frame.data() + SLAVE_LEN, frame_len - SLAVE_LEN - SER_RC_LEN);
    // }
}