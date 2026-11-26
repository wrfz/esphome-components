#include "esphome/components/daikin_rotex_uart/unit_converter.h"
#include <gtest/gtest.h>
#include <cmath>

// R410A: gauge pressure of the outdoor unit (bar(g)) -> saturation temperature in °C.
// The table holds absolute pressure; the converter adds the ambient pressure.

static constexpr double AMBIENT = 1.01325;

TEST(UnitConverterTest, table_points) {
    EXPECT_NEAR(40.0, UnitConverter::r410a_saturation_temperature(24.26 - AMBIENT), 1e-6);
    EXPECT_NEAR(-30.0, UnitConverter::r410a_saturation_temperature(2.703 - AMBIENT), 1e-6);
    EXPECT_NEAR(71.0, UnitConverter::r410a_saturation_temperature(48.67 - AMBIENT), 1e-6);  // upper end
    EXPECT_NEAR(-65.0, UnitConverter::r410a_saturation_temperature(0.482 - AMBIENT), 1e-6); // lower end
}

TEST(UnitConverterTest, interpolates_between_points) {
    // halfway between 40 °C (24.26 bar(a)) and 41 °C (24.85 bar(a))
    EXPECT_NEAR(40.5, UnitConverter::r410a_saturation_temperature((24.26 + 24.85) / 2 - AMBIENT), 1e-6);
}

TEST(UnitConverterTest, gauge_pressure_of_the_hpsu) {
    // 18.0 bar(g) = 19.01 bar(a): between 30 °C (18.89 bar(a)) and 31 °C (19.39 bar(a))
    EXPECT_NEAR(30.2465, UnitConverter::r410a_saturation_temperature(18.0), 1e-4);
    // standstill at about 0 °C: 7.1 bar(g) = 8.11 bar(a)
    EXPECT_NEAR(0.4, UnitConverter::r410a_saturation_temperature(7.1), 0.05);
}

TEST(UnitConverterTest, outside_table_is_nan) {
    EXPECT_TRUE(std::isnan(UnitConverter::r410a_saturation_temperature(-0.6)));  // below 0.482 bar(a)
    EXPECT_TRUE(std::isnan(UnitConverter::r410a_saturation_temperature(48.0)));  // above 48.67 bar(a)
    EXPECT_TRUE(std::isnan(UnitConverter::r410a_saturation_temperature(NAN)));
}
