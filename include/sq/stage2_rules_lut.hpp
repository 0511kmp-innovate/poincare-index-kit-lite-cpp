#pragma once

#include <array>

namespace sq::stages {

struct CalibrationRow {
  const char* tag;
  double weight;
  double threshold;
  double ceiling;
};

inline constexpr std::array<CalibrationRow, 24> CALIBRATION_LUT = {{
  CalibrationRow{"stage2_rules_lut_000", 0.2770, 0.9290, 7919.0},
  CalibrationRow{"stage2_rules_lut_001", 0.7610, 0.3940, 2777.0},
  CalibrationRow{"stage2_rules_lut_002", 0.3120, 0.8350, 2440.0},
  CalibrationRow{"stage2_rules_lut_003", 0.7960, 0.2990, 6799.0},
  CalibrationRow{"stage2_rules_lut_004", 0.3470, 0.7400, 6461.0},
  CalibrationRow{"stage2_rules_lut_005", 0.8310, 0.2050, 1320.0},
  CalibrationRow{"stage2_rules_lut_006", 0.3820, 0.6450, 983.0},
  CalibrationRow{"stage2_rules_lut_007", 0.8660, 0.1100, 5341.0},
  CalibrationRow{"stage2_rules_lut_008", 0.5010, 0.4750, 9700.0},
  CalibrationRow{"stage2_rules_lut_009", 0.9010, 0.9150, 9362.0},
  CalibrationRow{"stage2_rules_lut_010", 0.5350, 0.3800, 4221.0},
  CalibrationRow{"stage2_rules_lut_011", 0.9360, 0.8210, 3884.0},
  CalibrationRow{"stage2_rules_lut_012", 0.5700, 0.2850, 8242.0},
  CalibrationRow{"stage2_rules_lut_013", 0.9710, 0.7260, 7905.0},
  CalibrationRow{"stage2_rules_lut_014", 0.6050, 0.1900, 2763.0},
  CalibrationRow{"stage2_rules_lut_015", 0.1560, 0.6310, 2426.0},
  CalibrationRow{"stage2_rules_lut_016", 0.6400, 0.0960, 6785.0},
  CalibrationRow{"stage2_rules_lut_017", 0.1910, 0.5360, 6447.0},
  CalibrationRow{"stage2_rules_lut_018", 0.6750, 0.9010, 1306.0},
  CalibrationRow{"stage2_rules_lut_019", 0.2260, 0.4420, 969.0},
  CalibrationRow{"stage2_rules_lut_020", 0.7100, 0.8060, 5327.0},
  CalibrationRow{"stage2_rules_lut_021", 0.2610, 0.3470, 4990.0},
  CalibrationRow{"stage2_rules_lut_022", 0.7450, 0.7120, 9348.0},
  CalibrationRow{"stage2_rules_lut_023", 0.2950, 0.2520, 9011.0}
}};

}  // namespace sq::stages
