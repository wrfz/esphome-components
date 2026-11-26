#pragma once

#include "esphome/components/daikin_rotex_uart/MessageManager.h"
#include "esphome/components/daikin_rotex_uart/sensors.h"
#include "esphome/components/daikin_rotex_uart/protocol.h"
#include "esphome/components/text_sensor/text_sensor.h"
#include "esphome/components/uart/uart.h"
#include "esphome/core/component.h"
#include <array>
#include <list>
#include <vector>

namespace esphome {

class EntityBase;

namespace uart {
    class UARTComponent;
}

namespace daikin_rotex_uart {

class DaikinRotexUARTComponent: public Component, public uart::UARTDevice {
 public:
    using TVoidFunc = std::function<void()>;

    DaikinRotexUARTComponent();
    void setup() override;
    void loop() override;

    void set_protocol_from_config(TProtocol protocol);

    void set_project_git_hash(text_sensor::TextSensor* pSensor, std::string const& hash);
    void set_thermal_power_sensor(UartSensor* pSensor);
    void set_thermal_power_sensor_raw(UartSensor* pSensor);
    void set_temperature_spread(UartSensor* pSensor);
    void set_temperature_spread_raw(UartSensor* pSensor);
    void set_subcooling(UartSensor* pSensor);
    void set_discharge_superheat(UartSensor* pSensor);
    void set_manifest_action_name(const char* action_name);
    void add_manifest_page(const char* page);

    void add_entity(UartSensor* pEntity);
    void add_entity(UartBinarySensor* pEntity);
    void add_entity(UartTextSensor* pEntity);

private:
    void add_base_entity(TEntity* pEntity);

    void on_post_handle(TEntity* pEntity, TEntity::TVariant const& current, TEntity::TVariant const& previous);

    void updateState(std::string const& id);

    void update_thermal_power();
    void update_temperature_spread();
    static constexpr size_t OUTDOOR_FRAME_SIZE = 5;
    using TOutdoorFrame = std::array<float, OUTDOOR_FRAME_SIZE>;
    static const std::array<const char*, OUTDOOR_FRAME_SIZE> OUTDOOR_FRAME_VALUES;

    void update_refrigerant_circuit();
    void update_refrigerant_state();
    bool heating_with_compressor() const;
    TOutdoorFrame outdoor_frame() const;
    static bool same_frame(TOutdoorFrame const& a, TOutdoorFrame const& b);

    TMessageManager m_message_manager;
    text_sensor::TextSensor* m_project_git_hash_sensor;

    UartSensor* m_thermal_power_sensor;
    UartSensor* m_thermal_power_raw_sensor;
    UartSensor* m_temperature_spread_sensor;
    UartSensor* m_temperature_spread_raw_sensor;
    UartSensor* m_subcooling_sensor;
    UartSensor* m_discharge_superheat_sensor;
    bool m_refrigerant_heating = false;  // heating with running compressor, at the last check
    TOutdoorFrame m_refrigerant_frame{};  // 0x20 values of the last calculation (or of the start)

    TProtocol m_protocol_from_config = TProtocol::AUTO;

    std::string m_project_git_hash;
    const char* m_manifest_action_name = nullptr;
    std::vector<const char*> m_manifest_pages;
};

inline void DaikinRotexUARTComponent::set_protocol_from_config(TProtocol protocol) {
    m_protocol_from_config = protocol;
}

inline void DaikinRotexUARTComponent::set_project_git_hash(text_sensor::TextSensor* pSensor, std::string const& hash) {
    m_project_git_hash_sensor = pSensor;
    m_project_git_hash = hash;
}

inline void DaikinRotexUARTComponent::set_thermal_power_sensor(UartSensor* pSensor) {
    m_thermal_power_sensor = pSensor;
    pSensor->set_smooth(true);
}

inline void DaikinRotexUARTComponent::set_thermal_power_sensor_raw(UartSensor* pSensor) {
    m_thermal_power_raw_sensor = pSensor;
}

inline void DaikinRotexUARTComponent::set_temperature_spread(UartSensor* pSensor) {
    m_temperature_spread_sensor = pSensor;
    pSensor->set_smooth(true);
    //pSensor->set_logging(true);
}

inline void DaikinRotexUARTComponent::set_temperature_spread_raw(UartSensor* pSensor) {
    m_temperature_spread_raw_sensor = pSensor;
}

inline void DaikinRotexUARTComponent::set_subcooling(UartSensor* pSensor) {
    m_subcooling_sensor = pSensor;
}

inline void DaikinRotexUARTComponent::set_discharge_superheat(UartSensor* pSensor) {
    m_discharge_superheat_sensor = pSensor;
}

inline void DaikinRotexUARTComponent::set_manifest_action_name(const char* action_name) {
    m_manifest_action_name = action_name;
}

inline void DaikinRotexUARTComponent::add_manifest_page(const char* page) {
    m_manifest_pages.push_back(page);
}

} // namespace daikin_rotex_uart
} // namespace esphome