/**
 * @file rm_modbus.h
 * @author DreamFox (foxofdream@hotmail.com)
 * @version V1.0.0
 * @date 2026-02-10
 * @brief RM MODBUS
 */
#ifndef __RM_MODBUS_H__
#define __RM_MODBUS_H__

#include <array>
#include <cstdint>
#include <span>
#include <sys/stat.h>

namespace rm {

/**
 * @brief MODBUS 模式
 */
enum class MB_MODE { RTU, TCP, ASCII };

/**
 * @brief PDU 类型
 */
enum class MB_PDU_TYPE { REQ, RSP };

/**
 * @brief 功能码
 */
enum class MB_FUNC {
    READ_COILS = 0x01, /*!< 读线圈 */
};

class Modbus {
    /**
     * ADU - 应用数据单元
     */

  protected:
    /**
     * +----------+----------+-----------+
     * |     0    |  1 ~ 247 | 248 ~ 255 |
     * +==========+==========+===========+
     * | 广播地址 | 从站地址 |    保留   |
     * +----------+----------+-----------+
     */
    static constexpr uint8_t SLAVE_LEN = 1;                                      /*!< 从站地址长度 */
    static constexpr uint8_t SLAVE_MIN = 1;                                      /*!< 从站地址最小值 */
    static constexpr uint8_t SLAVE_MAX = 247;                                    /*!< 从站地址最大值 */
    static constexpr uint16_t ADU_LEN_MAX = 256;                                 /*!< 应用数据单元最大长度 */
    static constexpr uint8_t SER_RC_LEN = 2;                                     /*!< 校验码 (CRC&LRC) 长度 (CRC16) */
    static constexpr uint8_t SER_PDU_MAX = ADU_LEN_MAX - SLAVE_LEN - SER_RC_LEN; /*!< 串行链路 PDU 最大长度 */

    static constexpr uint8_t MBAP_UID = 6; /*!< 单元标识符位置 */

    static constexpr uint8_t MBAP_LEN = 7;            /*!< MBAP 长度 */
    using frame_t = std::array<uint8_t, ADU_LEN_MAX>; /*!< 数据帧类型 */
    using mbap_t = std::array<uint8_t, MBAP_LEN>;     /*!< MBAP 类型 */

    /**
     * @brief 错误码
     */
    enum class Error {
        NONE = 0,         /*!< 无错误 */
        SLAVE_RANGE = -1, /*!< 从站地址范围错误 (1~247) */
    };

  public:
    /**
     * @brief 设置从站地址
     * @param[in]     slave 地址
     * @return Error 结果
     */
    Error setSlave(uint8_t slave);

    /**
     * @brief 模式切换
     * @param[in]     pdu_type PDU 类型
     * @param[in]     new_mode 新模式
     * @return bool 模式切换结果
     */
    bool modeTurn(MB_PDU_TYPE pdu_type, MB_MODE new_mode);

    /**
     * @brief 获取数据帧
     * @param[out]       frame 数据帧
     * @param[out]       len   数据帧长度
     * @return uint16_t 识别码
     */
    uint16_t getFrame(const uint8_t *frame, uint16_t &len);

    void makeReqReadCoils(uint16_t addr, uint16_t len);

  private:
    uint8_t _uid;      /*!< 唯一标识符 */
    mbap_t _mbap;      /*!< MBAP 备份 */
    uint8_t _slave;    /*!< 从站地址 */
    MB_MODE _req_mode; /*!< 请求模式 */
    MB_MODE _rsp_mode; /*!< 响应模式 */
    frame_t cache;     /*!< 数据缓存 */
    frame_t _req_buf;  /*!< 请求数据缓存 */
    uint16_t _req_len; /*!< 请求数据长度 */
    frame_t _rsp_buf;  /*!< 响应数据缓存 */
    uint16_t _rsp_len; /*!< 响应数据长度 */

    /**
     * @brief 更新唯一标识符
     */
    void uidUpdate();

    /**
     * @brief 转换为ASCII
     * @param[in]     frame 数据帧
     */
    void toASCII(std::span<uint16_t> frame);

    /**
     * @brief 转换为RTU
     * @param[in]     frame 数据帧
     */
    void toRTU(std::span<uint16_t> frame);

    /**
     * @brief 16位无符号数转换为ASCII
     * @param[in]     val 16位无符号数
     * @param[out]    buf ASCII数据
     */
    void u16ToAscii(uint16_t val, uint16_t *buf);
};

class ModbusASCII : public Modbus {

    static constexpr uint16_t ASCII_ADU_LEN_MAX = 513; /*!< ASCII ADU 最大长度 */

  private:
    MB_MODE _mode = MB_MODE::ASCII;   /*!< 模式(ASCII) */
    std::array<uint8_t, 256> req_buf; /*!< 请求数据缓存 */
    std::array<uint8_t, 256> rsp_buf; /*!< 响应数据缓存 */
};

} // namespace rm

#endif // __RM_MODBUS_H__