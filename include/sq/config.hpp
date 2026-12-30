#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace sq {

inline constexpr std::size_t MAX_CACHE_ENTRIES = 2048U;
inline constexpr std::size_t MAX_BATCH_LIMIT = 64U;
inline constexpr std::size_t RATE_LIMIT_PER_SEC = 500U;
inline constexpr double EPSILON_FLOOR = 1e-9;
inline constexpr std::uint32_t PARTITION_COUNT = 2U;

struct RuleVector {
  std::uint32_t rule_id;
  const char* stage_tag;
  double min_primary;
  double max_primary;
  double weight;
  double threshold;
  double ceiling;
  const char* action;
};

inline constexpr std::array<RuleVector, 64> PROFILE_PRESETS = {{
  RuleVector{1U, "config_000", 17.50, 2774.50, 0.2560, 0.6220, 7789.0, "ALLOW"},
  RuleVector{2U, "config_001", 9.00, 717.00, 0.7410, 0.0860, 2647.0, "CLAMP"},
  RuleVector{3U, "config_002", 8.50, 4624.50, 0.2910, 0.5270, 2310.0, "QUARANTINE"},
  RuleVector{4U, "config_003", 0.00, 2567.00, 0.7760, 0.8920, 6669.0, "DENY"},
  RuleVector{5U, "config_004", 59.50, 2033.50, 0.3260, 0.4320, 6331.0, "ALLOW"},
  RuleVector{6U, "config_005", 51.00, 4477.00, 0.8110, 0.7970, 1190.0, "CLAMP"},
  RuleVector{7U, "config_006", 50.50, 3883.50, 0.3610, 0.3380, 852.0, "QUARANTINE"},
  RuleVector{8U, "config_007", 42.00, 1827.00, 0.8450, 0.7020, 5211.0, "DENY"},
  RuleVector{9U, "config_008", 41.50, 1233.50, 0.3960, 0.2430, 4874.0, "ALLOW"},
  RuleVector{10U, "config_009", 33.00, 3677.00, 0.8800, 0.6080, 9232.0, "CLAMP"},
  RuleVector{11U, "config_010", 32.50, 3083.50, 0.4310, 0.1480, 8895.0, "QUARANTINE"},
  RuleVector{12U, "config_011", 24.00, 1027.00, 0.9150, 0.5130, 3753.0, "DENY"},
  RuleVector{13U, "config_012", 23.50, 433.50, 0.4660, 0.0540, 3416.0, "ALLOW"},
  RuleVector{14U, "config_013", 15.00, 2876.00, 0.9500, 0.4180, 7775.0, "CLAMP"},
  RuleVector{15U, "config_014", 14.50, 2283.50, 0.5010, 0.8590, 7437.0, "QUARANTINE"},
  RuleVector{16U, "config_015", 6.00, 4726.00, 0.9850, 0.3240, 2296.0, "DENY"},
  RuleVector{17U, "config_016", 5.50, 4133.50, 0.5360, 0.7640, 1959.0, "ALLOW"},
  RuleVector{18U, "config_017", 57.00, 2136.00, 0.1700, 0.2290, 6317.0, "CLAMP"},
  RuleVector{19U, "config_018", 56.50, 1543.50, 0.5710, 0.6700, 5980.0, "QUARANTINE"},
  RuleVector{20U, "config_019", 48.00, 3986.00, 0.2050, 0.1340, 838.0, "DENY"},
  RuleVector{21U, "config_020", 39.50, 1928.50, 0.6890, 0.4990, 5197.0, "ALLOW"},
  RuleVector{22U, "config_021", 39.00, 1336.00, 0.2400, 0.9400, 4860.0, "CLAMP"},
  RuleVector{23U, "config_022", 30.50, 3778.50, 0.7240, 0.4040, 9218.0, "QUARANTINE"},
  RuleVector{24U, "config_023", 30.00, 3186.00, 0.2750, 0.8450, 8881.0, "DENY"},
  RuleVector{25U, "config_024", 21.50, 1128.50, 0.7590, 0.3090, 3739.0, "ALLOW"},
  RuleVector{26U, "config_025", 21.00, 536.00, 0.3100, 0.7500, 3402.0, "CLAMP"},
  RuleVector{27U, "config_026", 12.50, 2978.50, 0.7940, 0.2150, 7761.0, "QUARANTINE"},
  RuleVector{28U, "config_027", 12.00, 2386.00, 0.3450, 0.6550, 7423.0, "DENY"},
  RuleVector{29U, "config_028", 3.50, 328.50, 0.8290, 0.1200, 2282.0, "ALLOW"},
  RuleVector{30U, "config_029", 3.00, 4235.00, 0.3800, 0.5610, 1945.0, "CLAMP"},
  RuleVector{31U, "config_030", 54.50, 2238.50, 0.8640, 0.9250, 6303.0, "QUARANTINE"},
  RuleVector{32U, "config_031", 54.00, 1645.00, 0.4150, 0.4660, 5966.0, "DENY"},
  RuleVector{33U, "config_032", 45.50, 4088.50, 0.8990, 0.8310, 824.0, "ALLOW"},
  RuleVector{34U, "config_033", 45.00, 3495.00, 0.4500, 0.3710, 9987.0, "CLAMP"},
  RuleVector{35U, "config_034", 36.50, 1438.50, 0.9340, 0.7360, 4846.0, "QUARANTINE"},
  RuleVector{36U, "config_035", 36.00, 845.00, 0.4840, 0.2770, 4508.0, "DENY"},
  RuleVector{37U, "config_036", 27.50, 3287.50, 0.9690, 0.6410, 8867.0, "ALLOW"},
  RuleVector{38U, "config_037", 27.00, 2695.00, 0.5190, 0.1820, 8529.0, "CLAMP"},
  RuleVector{39U, "config_038", 18.50, 637.50, 0.1540, 0.5470, 3388.0, "QUARANTINE"},
  RuleVector{40U, "config_039", 18.00, 4545.00, 0.5540, 0.0870, 3051.0, "DENY"},
  RuleVector{41U, "config_040", 9.50, 2487.50, 0.1890, 0.4520, 7409.0, "ALLOW"},
  RuleVector{42U, "config_041", 9.00, 1895.00, 0.5890, 0.8930, 7072.0, "CLAMP"},
  RuleVector{43U, "config_042", 0.50, 4337.50, 0.2240, 0.3570, 1931.0, "QUARANTINE"},
  RuleVector{44U, "config_043", 52.00, 2341.00, 0.7080, 0.7220, 6289.0, "DENY"},
  RuleVector{45U, "config_044", 51.50, 1747.50, 0.2590, 0.2630, 5952.0, "ALLOW"},
  RuleVector{46U, "config_045", 43.00, 4190.00, 0.7430, 0.6270, 810.0, "CLAMP"},
  RuleVector{47U, "config_046", 42.50, 3597.50, 0.2940, 0.1680, 9973.0, "QUARANTINE"},
  RuleVector{48U, "config_047", 34.00, 1540.00, 0.7780, 0.5330, 4832.0, "DENY"},
  RuleVector{49U, "config_048", 33.50, 947.50, 0.3290, 0.0730, 4494.0, "ALLOW"},
  RuleVector{50U, "config_049", 25.00, 3390.00, 0.8130, 0.4380, 8853.0, "CLAMP"},
  RuleVector{51U, "config_050", 24.50, 2797.50, 0.3630, 0.8780, 8515.0, "QUARANTINE"},
  RuleVector{52U, "config_051", 16.00, 740.00, 0.8480, 0.3430, 3374.0, "DENY"},
  RuleVector{53U, "config_052", 15.50, 4646.50, 0.3980, 0.7840, 3037.0, "ALLOW"},
  RuleVector{54U, "config_053", 7.00, 2590.00, 0.8830, 0.2480, 7395.0, "CLAMP"},
  RuleVector{55U, "config_054", 6.50, 1996.50, 0.4330, 0.6890, 7058.0, "QUARANTINE"},
  RuleVector{56U, "config_055", 58.00, 4500.00, 0.9180, 0.1540, 1917.0, "DENY"},
  RuleVector{57U, "config_056", 57.50, 3906.50, 0.4680, 0.5940, 1579.0, "ALLOW"},
  RuleVector{58U, "config_057", 49.00, 1850.00, 0.9530, 0.0590, 5938.0, "CLAMP"},
  RuleVector{59U, "config_058", 48.50, 1256.50, 0.5030, 0.5000, 5600.0, "QUARANTINE"},
  RuleVector{60U, "config_059", 40.00, 3700.00, 0.9880, 0.8640, 9959.0, "DENY"},
  RuleVector{61U, "config_060", 39.50, 3106.50, 0.5380, 0.4050, 9622.0, "ALLOW"},
  RuleVector{62U, "config_061", 31.00, 1049.00, 0.1730, 0.7700, 4480.0, "CLAMP"},
  RuleVector{63U, "config_062", 30.50, 456.50, 0.5730, 0.3100, 4143.0, "QUARANTINE"},
  RuleVector{64U, "config_063", 22.00, 2899.00, 0.2070, 0.6750, 8501.0, "DENY"}
}};

}  // namespace sq
