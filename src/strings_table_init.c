/* strings_table_init 0x1d95b0: the game's text tables and the start-up function that fills them.
 *
 * Byte for byte the original's (match_check.py: MATCH, 2026-12-24). The function is never written out: these are
 * globals whose starting values depend on another global (strings_res), so the C++ compiler writes the function that
 * fills them, and the game runs it before main (STATIC_INIT, include/rlh.h). strings_res is still 0 then, so each
 * entry comes out as the plain offset of its text in strings.res, which is what string_lookup reads (verified). The
 * tables, their order and every offset are read from the original's stores (verified: 1026 of them). script_texts
 * holds one entry. */
#include "strings.h"
#include "screen.h"
#include "journal.h"
#include "automap.h"
#include "container.h"
#include "ui_draw.h"
#include "player.h"
#include "script_actions.h"

#define BUILT_AS_CXX
#define STATIC_INIT strings_table_init

char *goal_texts_slot2[] = {
    strings_res + 0, strings_res + 46, strings_res + 78, strings_res + 120, strings_res + 162,
    strings_res + 198,
};

char *goal_texts_slot3[] = {
    strings_res + 243, strings_res + 291, strings_res + 324, strings_res + 372, strings_res + 393,
    strings_res + 416, strings_res + 439, strings_res + 496, strings_res + 531, strings_res + 587,
    strings_res + 629, strings_res + 672,
};

char *goal_texts_slot4[] = {
    strings_res + 714, strings_res + 747, strings_res + 770, strings_res + 789, strings_res + 809,
    strings_res + 826, strings_res + 860, strings_res + 890, strings_res + 922, strings_res + 971,
    strings_res + 996,
};

char *goal_texts_slot5[] = {
    strings_res + 1030, strings_res + 1068, strings_res + 1101, strings_res + 1157, strings_res + 1206,
    strings_res + 1241, strings_res + 1280, strings_res + 1307, strings_res + 1345, strings_res + 1368,
    strings_res + 1401, strings_res + 1435, strings_res + 1464, strings_res + 1497, strings_res + 1532,
    strings_res + 1578,
};

char *goal_texts_slot6[] = {
    strings_res + 1614, strings_res + 1640, strings_res + 1699, strings_res + 1735, strings_res + 1763,
};

char *goal_texts_slot7[] = {
    strings_res + 1801, strings_res + 1844, strings_res + 1873, strings_res + 1923, strings_res + 1962,
    strings_res + 1991, strings_res + 2054, strings_res + 2081,
};

char *goal_texts_slot8[] = {
    strings_res + 2130, strings_res + 2159, strings_res + 2194, strings_res + 2234, strings_res + 2264,
    strings_res + 2294, strings_res + 2321, strings_res + 2348, strings_res + 2374, strings_res + 2392,
    strings_res + 2469, strings_res + 2526, strings_res + 2551, strings_res + 2589, strings_res + 2624,
    strings_res + 2652, strings_res + 2689, strings_res + 2717, strings_res + 2770, strings_res + 2813,
};

char *goal_texts_slot9[] = {
    strings_res + 2863, strings_res + 2899, strings_res + 2945, strings_res + 3001, strings_res + 3046,
    strings_res + 3100, strings_res + 3146, strings_res + 3228, strings_res + 3286, strings_res + 3329,
    strings_res + 3364, strings_res + 3397, strings_res + 3442, strings_res + 3491, strings_res + 3540,
};

char *journal_titles[] = {
    strings_res + 3588, strings_res + 3589, strings_res + 3601, strings_res + 3616, strings_res + 3634,
    strings_res + 3648, strings_res + 3670, strings_res + 3692, strings_res + 3714, strings_res + 3736,
    strings_res + 3749, strings_res + 3761, strings_res + 3779, strings_res + 3795, strings_res + 3811,
    strings_res + 3827, strings_res + 3843, strings_res + 3861, strings_res + 3880, strings_res + 3907,
    strings_res + 3934, strings_res + 3944, strings_res + 3954, strings_res + 3963, strings_res + 3980,
    strings_res + 4004, strings_res + 4020, strings_res + 4037, strings_res + 4056, strings_res + 4074,
    strings_res + 4093, strings_res + 4107, strings_res + 4121, strings_res + 4135, strings_res + 4150,
    strings_res + 4170, strings_res + 4182, strings_res + 4196, strings_res + 4210, strings_res + 4220,
    strings_res + 4236, strings_res + 4245, strings_res + 4263, strings_res + 4276, strings_res + 4296,
    strings_res + 4310, strings_res + 4330, strings_res + 4342, strings_res + 4353, strings_res + 4370,
    strings_res + 4382, strings_res + 4406, strings_res + 4423, strings_res + 4435, strings_res + 4461,
    strings_res + 4478, strings_res + 4490, strings_res + 4515, strings_res + 4522, strings_res + 4550,
    strings_res + 4574, strings_res + 4589, strings_res + 4609, strings_res + 4628, strings_res + 4641,
    strings_res + 4669, strings_res + 4689, strings_res + 4695, strings_res + 4708,
};

char *journal_bodies[] = {
    strings_res + 4718, strings_res + 4719, strings_res + 4831, strings_res + 5129, strings_res + 5295,
    strings_res + 5354, strings_res + 5512, strings_res + 5608, strings_res + 5704, strings_res + 5847,
    strings_res + 5977, strings_res + 6025, strings_res + 6085, strings_res + 6245, strings_res + 6340,
    strings_res + 6424, strings_res + 6506, strings_res + 6575, strings_res + 6772, strings_res + 7026,
    strings_res + 7214, strings_res + 7464, strings_res + 7624, strings_res + 7870, strings_res + 7965,
    strings_res + 8199, strings_res + 8290, strings_res + 8409, strings_res + 8518, strings_res + 8580,
    strings_res + 8817, strings_res + 8903, strings_res + 8941, strings_res + 8994, strings_res + 9175,
    strings_res + 9314, strings_res + 9434, strings_res + 9505, strings_res + 9577, strings_res + 9875,
    strings_res + 9956, strings_res + 10040, strings_res + 10118, strings_res + 10267, strings_res + 10378,
    strings_res + 10396, strings_res + 10576, strings_res + 10650, strings_res + 10716, strings_res + 10856,
    strings_res + 10928, strings_res + 11031, strings_res + 11101, strings_res + 11212, strings_res + 11223,
    strings_res + 11529, strings_res + 11581, strings_res + 11629, strings_res + 11736, strings_res + 11794,
    strings_res + 11878, strings_res + 12035, strings_res + 12321, strings_res + 12397, strings_res + 12644,
    strings_res + 12866, strings_res + 12965, strings_res + 13013, strings_res + 13059,
};

char *automap_legend_names[] = {
    strings_res + 13114, strings_res + 13115, strings_res + 13129, strings_res + 13138, strings_res + 13156,
    strings_res + 13171, strings_res + 13179, strings_res + 13188, strings_res + 13204, strings_res + 13219,
    strings_res + 13236, strings_res + 13246, strings_res + 13261, strings_res + 13272, strings_res + 13283,
    strings_res + 13291, strings_res + 13296, strings_res + 13312, strings_res + 13331, strings_res + 13350,
    strings_res + 13364, strings_res + 13384, strings_res + 13399, strings_res + 13418, strings_res + 13428,
    strings_res + 13446, strings_res + 13458, strings_res + 13476, strings_res + 13494, strings_res + 13513,
    strings_res + 13526, strings_res + 13541, strings_res + 13557, strings_res + 13566, strings_res + 13585,
    strings_res + 13604, strings_res + 13617, strings_res + 13637, strings_res + 13652, strings_res + 13669,
    strings_res + 13689, strings_res + 13701, strings_res + 13721, strings_res + 13738, strings_res + 13745,
    strings_res + 13754, strings_res + 13770, strings_res + 13784, strings_res + 13799, strings_res + 13808,
    strings_res + 13824, strings_res + 13833, strings_res + 13843, strings_res + 13852, strings_res + 13866,
    strings_res + 13875, strings_res + 13884, strings_res + 13898, strings_res + 13913, strings_res + 13931,
    strings_res + 13942, strings_res + 13957, strings_res + 13972, strings_res + 13988, strings_res + 14006,
    strings_res + 14023, strings_res + 14037, strings_res + 14054, strings_res + 14063, strings_res + 14076,
    strings_res + 14092, strings_res + 14111, strings_res + 14124, strings_res + 14130, strings_res + 14147,
    strings_res + 14154, strings_res + 14167, strings_res + 14181, strings_res + 14197, strings_res + 14215,
    strings_res + 14233, strings_res + 14251, strings_res + 14269, strings_res + 14287, strings_res + 14305,
    strings_res + 14323, strings_res + 14341, strings_res + 14359, strings_res + 14377, strings_res + 14396,
    strings_res + 14415, strings_res + 14429, strings_res + 14442, strings_res + 14456, strings_res + 14470,
    strings_res + 14484,
};

char *automap_label_names[] = {
    strings_res + 14501, strings_res + 14502, strings_res + 14504, strings_res + 14507, strings_res + 14511,
    strings_res + 14514, strings_res + 14516, strings_res + 14519, strings_res + 14523, strings_res + 14528,
    strings_res + 14531, strings_res + 14533, strings_res + 14536, strings_res + 14539,
};

char *item_names[] = {
    strings_res + 14544, strings_res + 14549, strings_res + 14554, strings_res + 14561, strings_res + 14565,
    strings_res + 14575, strings_res + 14594, strings_res + 14611, strings_res + 14617, strings_res + 14623,
    strings_res + 14628, strings_res + 14635, strings_res + 14639, strings_res + 14645, strings_res + 14656,
    strings_res + 14671, strings_res + 14680, strings_res + 14688, strings_res + 14705, strings_res + 14710,
    strings_res + 14715, strings_res + 14726, strings_res + 14732, strings_res + 14742, strings_res + 14752,
    strings_res + 14761, strings_res + 14767, strings_res + 14774, strings_res + 14786, strings_res + 14792,
    strings_res + 14798, strings_res + 14807, strings_res + 14814, strings_res + 14824, strings_res + 14830,
    strings_res + 14842, strings_res + 14855, strings_res + 14867, strings_res + 14876, strings_res + 14887,
    strings_res + 14899, strings_res + 14914, strings_res + 14923, strings_res + 14941, strings_res + 14957,
    strings_res + 14976, strings_res + 14987, strings_res + 14998, strings_res + 15007, strings_res + 15020,
    strings_res + 15028, strings_res + 15037, strings_res + 15050, strings_res + 15066, strings_res + 15073,
    strings_res + 15084, strings_res + 15096, strings_res + 15111, strings_res + 15123, strings_res + 15132,
    strings_res + 15144, strings_res + 15155, strings_res + 15172, strings_res + 15185, strings_res + 15197,
    strings_res + 15209, strings_res + 15226, strings_res + 15233, strings_res + 15242, strings_res + 15264,
    strings_res + 15276, strings_res + 15293, strings_res + 15311, strings_res + 15326, strings_res + 15340,
    strings_res + 15355, strings_res + 15362, strings_res + 15370, strings_res + 15379, strings_res + 15394,
    strings_res + 15408, strings_res + 15420, strings_res + 15425, strings_res + 15441, strings_res + 15458,
    strings_res + 15470, strings_res + 15476, strings_res + 15481, strings_res + 15490, strings_res + 15498,
    strings_res + 15505, strings_res + 15523, strings_res + 15543, strings_res + 15550, strings_res + 15556,
    strings_res + 15560, strings_res + 15566, strings_res + 15578, strings_res + 15591, strings_res + 15601,
    strings_res + 15608, strings_res + 15615, strings_res + 15620, strings_res + 15629, strings_res + 15635,
    strings_res + 15645, strings_res + 15654, strings_res + 15661, strings_res + 15666, strings_res + 15676,
    strings_res + 15692, strings_res + 15699, strings_res + 15707, strings_res + 15727, strings_res + 15741,
    strings_res + 15748, strings_res + 15762, strings_res + 15767, strings_res + 15780, strings_res + 15794,
    strings_res + 15803, strings_res + 15814, strings_res + 15836, strings_res + 15857, strings_res + 15862,
    strings_res + 15870, strings_res + 15881, strings_res + 15896, strings_res + 15906, strings_res + 15917,
    strings_res + 15928, strings_res + 15940, strings_res + 15952, strings_res + 15962, strings_res + 15979,
    strings_res + 15994, strings_res + 16011, strings_res + 16021, strings_res + 16031, strings_res + 16046,
    strings_res + 16052, strings_res + 16068, strings_res + 16082, strings_res + 16097, strings_res + 16115,
    strings_res + 16131, strings_res + 16149, strings_res + 16167, strings_res + 16181, strings_res + 16200,
    strings_res + 16211, strings_res + 16217, strings_res + 16221, strings_res + 16233, strings_res + 16242,
    strings_res + 16252, strings_res + 16270, strings_res + 16275, strings_res + 16291, strings_res + 16307,
    strings_res + 16319, strings_res + 16339, strings_res + 16350, strings_res + 16361, strings_res + 16375,
    strings_res + 16395, strings_res + 16401, strings_res + 16409, strings_res + 16423, strings_res + 16440,
    strings_res + 16455, strings_res + 16472, strings_res + 16491, strings_res + 16504, strings_res + 16525,
    strings_res + 16541, strings_res + 16560, strings_res + 16580, strings_res + 16596, strings_res + 16612,
    strings_res + 16629, strings_res + 16647, strings_res + 16665, strings_res + 16684, strings_res + 16703,
    strings_res + 16720, strings_res + 16738, strings_res + 16767, strings_res + 16794, strings_res + 16822,
    strings_res + 16844, strings_res + 16866, strings_res + 16889, strings_res + 16912, strings_res + 16935,
    strings_res + 16959, strings_res + 16988, strings_res + 17015, strings_res + 17043, strings_res + 17072,
    strings_res + 17099, strings_res + 17127, strings_res + 17149, strings_res + 17169, strings_res + 17190,
    strings_res + 17215, strings_res + 17240, strings_res + 17266, strings_res + 17290, strings_res + 17314,
    strings_res + 17339, strings_res + 17359, strings_res + 17374, strings_res + 17390, strings_res + 17402,
    strings_res + 17413, strings_res + 17436, strings_res + 17448, strings_res + 17456, strings_res + 17477,
    strings_res + 17489, strings_res + 17498, strings_res + 17514, strings_res + 17521, strings_res + 17539,
    strings_res + 17551, strings_res + 17565, strings_res + 17579, strings_res + 17592, strings_res + 17608,
    strings_res + 17624, strings_res + 17645, strings_res + 17661, strings_res + 17676, strings_res + 17690,
    strings_res + 17705, strings_res + 17721, strings_res + 17739, strings_res + 17756, strings_res + 17772,
    strings_res + 17789, strings_res + 17797, strings_res + 17811, strings_res + 17824, strings_res + 17832,
    strings_res + 17851, strings_res + 17862, strings_res + 17882, strings_res + 17906, strings_res + 17929,
    strings_res + 17954, strings_res + 17974, strings_res + 17992, strings_res + 18001, strings_res + 18012,
    strings_res + 18029, strings_res + 18046, strings_res + 18060, strings_res + 18075, strings_res + 18085,
    strings_res + 18096, strings_res + 18107, strings_res + 18119, strings_res + 18129, strings_res + 18143,
    strings_res + 18154, strings_res + 18167, strings_res + 18173, strings_res + 18188, strings_res + 18202,
    strings_res + 18211, strings_res + 18225, strings_res + 18239, strings_res + 18251, strings_res + 18263,
    strings_res + 18275, strings_res + 18287, strings_res + 18305, strings_res + 18328, strings_res + 18352,
    strings_res + 18372, strings_res + 18396, strings_res + 18420, strings_res + 18444, strings_res + 18468,
    strings_res + 18492, strings_res + 18505, strings_res + 18523, strings_res + 18530, strings_res + 18536,
    strings_res + 18542, strings_res + 18558, strings_res + 18575, strings_res + 18583, strings_res + 18591,
    strings_res + 18604, strings_res + 18614, strings_res + 18627, strings_res + 18644, strings_res + 18656,
    strings_res + 18669, strings_res + 18683, strings_res + 18697, strings_res + 18706, strings_res + 18719,
    strings_res + 18733, strings_res + 18748, strings_res + 18771, strings_res + 18788, strings_res + 18804,
    strings_res + 18816, strings_res + 18827, strings_res + 18838, strings_res + 18859, strings_res + 18881,
    strings_res + 18894, strings_res + 18907, strings_res + 18926, strings_res + 18941, strings_res + 18959,
    strings_res + 18981, strings_res + 18998, strings_res + 19016, strings_res + 19035, strings_res + 19060,
    strings_res + 19074, strings_res + 19092, strings_res + 19103, strings_res + 19123, strings_res + 19138,
    strings_res + 19157,
};

char *item_descriptions[] = {
    strings_res + 19171, strings_res + 19188, strings_res + 19196, strings_res + 19205, strings_res + 19226,
    strings_res + 19241, strings_res + 19249, strings_res + 19264, strings_res + 19270, strings_res + 19284,
    strings_res + 19299, strings_res + 19309, strings_res + 19321, strings_res + 19344, strings_res + 19366,
    strings_res + 19372, strings_res + 19381, strings_res + 19393, strings_res + 19409, strings_res + 19420,
    strings_res + 19432, strings_res + 19444, strings_res + 19457, strings_res + 19470, strings_res + 19481,
    strings_res + 19499, strings_res + 19515, strings_res + 19533, strings_res + 19544, strings_res + 19581,
    strings_res + 19616, strings_res + 19623, strings_res + 19640, strings_res + 19655, strings_res + 19671,
    strings_res + 19690, strings_res + 19707, strings_res + 19726, strings_res + 19745, strings_res + 19760,
    strings_res + 19780, strings_res + 19792, strings_res + 19799, strings_res + 19804, strings_res + 19817,
    strings_res + 19827, strings_res + 19838, strings_res + 19857, strings_res + 19880, strings_res + 19909,
    strings_res + 19953, strings_res + 19983, strings_res + 20011, strings_res + 20046, strings_res + 20083,
    strings_res + 20114, strings_res + 20145, strings_res + 20152, strings_res + 20175, strings_res + 20227,
    strings_res + 20245, strings_res + 20261, strings_res + 20279, strings_res + 20375, strings_res + 20389,
    strings_res + 20411, strings_res + 20476, strings_res + 20583, strings_res + 20689, strings_res + 20753,
    strings_res + 20814, strings_res + 20919, strings_res + 20985, strings_res + 21048, strings_res + 21155,
    strings_res + 21252, strings_res + 21349, strings_res + 21446, strings_res + 21521, strings_res + 21593,
    strings_res + 21709, strings_res + 21779, strings_res + 21846, strings_res + 21957, strings_res + 22028,
    strings_res + 22096, strings_res + 22208, strings_res + 22280, strings_res + 22349, strings_res + 22462,
    strings_res + 22541, strings_res + 22617, strings_res + 22737, strings_res + 22834, strings_res + 22931,
    strings_res + 23028, strings_res + 23101, strings_res + 23163, strings_res + 23269, strings_res + 23342,
    strings_res + 23412, strings_res + 23526, strings_res + 23564, strings_res + 23607, strings_res + 23624,
    strings_res + 23637, strings_res + 23693, strings_res + 23741, strings_res + 23856, strings_res + 23865,
    strings_res + 23932, strings_res + 23945, strings_res + 23955, strings_res + 23972, strings_res + 24008,
    strings_res + 24035, strings_res + 24067, strings_res + 24086, strings_res + 24115, strings_res + 24129,
    strings_res + 24158, strings_res + 24187, strings_res + 24214, strings_res + 24258, strings_res + 24286,
    strings_res + 24301, strings_res + 24338, strings_res + 24368, strings_res + 24399, strings_res + 24424,
    strings_res + 24448, strings_res + 24473, strings_res + 24519, strings_res + 24568, strings_res + 24582,
    strings_res + 24590, strings_res + 24610, strings_res + 24660, strings_res + 24693, strings_res + 24738,
    strings_res + 24796, strings_res + 24822, strings_res + 24858, strings_res + 24900, strings_res + 24910,
    strings_res + 24922, strings_res + 24940, strings_res + 24958, strings_res + 24973, strings_res + 24989,
    strings_res + 25000, strings_res + 25012, strings_res + 25024, strings_res + 25037, strings_res + 25048,
    strings_res + 25063, strings_res + 25075, strings_res + 25089, strings_res + 25096, strings_res + 25112,
    strings_res + 25127, strings_res + 25137, strings_res + 25190, strings_res + 25205, strings_res + 25218,
    strings_res + 25236, strings_res + 25255, strings_res + 25274, strings_res + 25328, strings_res + 25366,
    strings_res + 25408, strings_res + 25467, strings_res + 25492, strings_res + 25517, strings_res + 25542,
    strings_res + 25567, strings_res + 25592, strings_res + 25606, strings_res + 25625, strings_res + 25633,
    strings_res + 25728, strings_res + 25823, strings_res + 25840, strings_res + 25858, strings_res + 25951,
    strings_res + 25960, strings_res + 26022, strings_res + 26033, strings_res + 26047, strings_res + 26150,
    strings_res + 26283, strings_res + 26395, strings_res + 26491, strings_res + 26534, strings_res + 26630,
    strings_res + 26644, strings_res + 26770, strings_res + 26880, strings_res + 26904,
};

char *menu_row_names[] = {
    strings_res + 26922, strings_res + 26927, strings_res + 26932, strings_res + 26937, strings_res + 26946,
    strings_res + 26952, strings_res + 26958, strings_res + 26968,
};

char *system_texts[] = {
    strings_res + 26976, strings_res + 26990, strings_res + 27000, strings_res + 27015, strings_res + 27045,
    strings_res + 27055, strings_res + 27083, strings_res + 27105, strings_res + 27116, strings_res + 27132,
    strings_res + 27143, strings_res + 27146, strings_res + 27150, strings_res + 27160, strings_res + 27165,
    strings_res + 27172, strings_res + 27187, strings_res + 27194, strings_res + 27203, strings_res + 27213,
    strings_res + 27227, strings_res + 27255, strings_res + 27262, strings_res + 27267, strings_res + 27273,
    strings_res + 27288, strings_res + 27300, strings_res + 27306,
};

char *controls_scheme_names[] = {
    strings_res + 27325, strings_res + 27332, strings_res + 27339,
};

char *controls_action_names[] = {
    strings_res + 27346, strings_res + 27355, strings_res + 27375, strings_res + 27389, strings_res + 27404,
    strings_res + 27421, strings_res + 27439, strings_res + 27452, strings_res + 27464, strings_res + 27476,
    strings_res + 27485, strings_res + 27493, strings_res + 27497, strings_res + 27512, strings_res + 27525,
    strings_res + 27538,
};

char *audio_setting_names[] = {
    strings_res + 27550, strings_res + 27557, strings_res + 27562, strings_res + 27571,
};

char *script_texts[] = {
    strings_res + 27578,
};

char *button_prompt_texts[] = {
    strings_res + 27600, strings_res + 27609, strings_res + 27617, strings_res + 27638, strings_res + 27665,
    strings_res + 27694, strings_res + 27708,
};

char *inventory_texts[] = {
    strings_res + 27718, strings_res + 27726, strings_res + 27732, strings_res + 27740, strings_res + 27761,
    strings_res + 27782, strings_res + 27803, strings_res + 27817, strings_res + 27834, strings_res + 27852,
    strings_res + 27869, strings_res + 27886, strings_res + 27902, strings_res + 27918, strings_res + 27930,
};

char *cct_option_names[] = {
    strings_res + 27935, strings_res + 27947, strings_res + 27956, strings_res + 27962, strings_res + 27977,
};

char *inventory_tab_names[] = {
    strings_res + 27982, strings_res + 27985, strings_res + 27993, strings_res + 28003, strings_res + 28011,
};

char *item_combine_texts[] = {
    strings_res + 28014, strings_res + 28030, strings_res + 28043, strings_res + 28061, strings_res + 28084,
    strings_res + 28104, strings_res + 28111, strings_res + 28115, strings_res + 28118,
};

char *journal_texts[] = {
    strings_res + 28128, strings_res + 28171, strings_res + 28191, strings_res + 28227, strings_res + 28243,
    strings_res + 28249, strings_res + 28255, strings_res + 28263,
};

char *automap_texts[] = {
    strings_res + 28268, strings_res + 28286, strings_res + 28304, strings_res + 28322,
};

char *controller_card_texts[] = {
    strings_res + 28338, strings_res + 28443, strings_res + 28501, strings_res + 28610, strings_res + 28777,
    strings_res + 28909, strings_res + 29043, strings_res + 29167, strings_res + 29266, strings_res + 29389,
    strings_res + 29440, strings_res + 29459, strings_res + 29476, strings_res + 29557, strings_res + 29654,
    strings_res + 29683, strings_res + 29742, strings_res + 29836, strings_res + 29976, strings_res + 30059,
    strings_res + 30140, strings_res + 30236, strings_res + 30400, strings_res + 30487,
};

char *continue_messages[] = {
    strings_res + 30570, strings_res + 30588, strings_res + 30669, strings_res + 30707, strings_res + 30781,
    strings_res + 30808, strings_res + 30874, strings_res + 30884,
};

char *weapon_disabled_texts[] = {
    strings_res + 30970, strings_res + 30999, strings_res + 31037, strings_res + 31094,
};

char *main_menu_texts[] = {
    strings_res + 31144, strings_res + 31153, strings_res + 31163, strings_res + 31171, strings_res + 31197,
    strings_res + 31225,
};
