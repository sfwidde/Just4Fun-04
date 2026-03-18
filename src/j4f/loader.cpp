/*
	"Just4Fun" Vice City: Multiplayer (VC:MP) 0.4 server
	https://github.com/sfwidde/Just4Fun-04

	Copyright (C) 2026  sfwidde (Kelvin)

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, either version 3 of the License, or
	(at your option) any later version.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#include "loader.hpp"
#include "entity/player.hpp"
#include "main.hpp"
#include "logger.hpp"
#include "callbacks/playercmdhandlers.hpp"
#include "callbacks/timercallbacks.hpp"
#include <util/math.hpp>
#include <util/common.hpp>
#include <util/time.hpp>

// -----------------------------------------------------------------------------
// ** Conversions from 0.3z R2 to 0.4 **
// -----------------------------------------------------------------------------

static inline float R2AngleTo04(float angle)
{
	// https://forum.vc-mp.org/index.php?topic=4229.msg31256#msg31256
	return (float)(angle * (M_PI / 180.0));
}

static inline void AddPlayerClassConverted(BYTE teamId, int skinId, float x, float y, float z, float angle, int weapon1, int weapon2, int weapon3)
{
	vcmpFunctions->AddPlayerClass(teamId, GetTeamColor(teamId).GetAsUInt(COLOR_RGB), skinId, x, y, z, R2AngleTo04(angle),
		weapon3, 1000, weapon2, 1000, weapon1, 1000); // 0.4 changed order of weapons, so we do it in reverse
}

static inline void CreateVehicleConverted(int modelId, float x, float y, float z, float angle, int col1, int col2)
{
	vcmpFunctions->CreateVehicle(modelId, WORLD_DEFAULT, x, y, z, R2AngleTo04(angle), col1, col2);
}

// -----------------------------------------------------------------------------

static inline void RegisterKeyBind(int32_t key)
{
	vcmpFunctions->RegisterKeyBind(vcmpFunctions->GetKeyBindUnusedSlot(), 0, key, 0x00, 0x00);
}

//static inline void CreateCheckpoint(float x, float y, float z, float radius, bool visible = false)
//{
//	vcmpFunctions->CreateCheckPoint(-1, WORLD_GLOBAL, 1, x, y, z, 255, 150, 225, (visible ? 255 : 0), radius);
//}

// -----------------------------------------------------------------------------

void ApplyServerSettings()
{
	vcmpFunctions->SetMaxPlayers(MAX_PLAYERS);
	vcmpFunctions->SetServerName("[0.4] " SERVER_NAME);
	vcmpFunctions->SetGameModeText(GAME_MODE_NAME);
	//vcmpFunctions->SetServerPassword();
	vcmpFunctions->SetServerOption(vcmpServerOptionSyncFrameLimiter,       0);
	vcmpFunctions->SetServerOption(vcmpServerOptionFrameLimiter,           1);
	vcmpFunctions->SetServerOption(vcmpServerOptionTaxiBoostJump,          1);
	vcmpFunctions->SetServerOption(vcmpServerOptionDriveOnWater,           0);
	vcmpFunctions->SetServerOption(vcmpServerOptionFastSwitch,             1);
	vcmpFunctions->SetServerOption(vcmpServerOptionFriendlyFire,           1);
	vcmpFunctions->SetServerOption(vcmpServerOptionDisableDriveBy,         0);
	vcmpFunctions->SetServerOption(vcmpServerOptionPerfectHandling,        0);
	vcmpFunctions->SetServerOption(vcmpServerOptionFlyingCars,             0);
	vcmpFunctions->SetServerOption(vcmpServerOptionJumpSwitch,             1);
	vcmpFunctions->SetServerOption(vcmpServerOptionShowMarkers,            1);
	vcmpFunctions->SetServerOption(vcmpServerOptionOnlyShowTeamMarkers,    0);
	vcmpFunctions->SetServerOption(vcmpServerOptionStuntBike,              0);
	vcmpFunctions->SetServerOption(vcmpServerOptionShootInAir,             0);
	vcmpFunctions->SetServerOption(vcmpServerOptionShowNameTags,           1);
	vcmpFunctions->SetServerOption(vcmpServerOptionJoinMessages,           1);
	vcmpFunctions->SetServerOption(vcmpServerOptionDeathMessages,          1);
	vcmpFunctions->SetServerOption(vcmpServerOptionChatTagsEnabled,        0);
	vcmpFunctions->SetServerOption(vcmpServerOptionUseClasses,             1);
	vcmpFunctions->SetServerOption(vcmpServerOptionWallGlitch,             1);
	vcmpFunctions->SetServerOption(vcmpServerOptionDisableBackfaceCulling, 0);
	vcmpFunctions->SetServerOption(vcmpServerOptionDisableHeliBladeDamage, 0);
	vcmpFunctions->SetServerOption(vcmpServerOptionDisableCrouch,          0);
	//vcmpFunctions->SetWorldBounds();
	//vcmpFunctions->SetWastedSettings();
	vcmpFunctions->SetTimeRate(2500); // 1 IRL hour = 1 IG day
	vcmpFunctions->SetHour(RandomInt32(0, 23));
	vcmpFunctions->SetMinute(RandomInt32(0, 59));
	//vcmpFunctions->SetWeather();
	//vcmpFunctions->SetGravity();
	//vcmpFunctions->SetGameSpeed();
	//vcmpFunctions->SetWaterLevel();
	//vcmpFunctions->SetMaximumFlightAltitude();
	//vcmpFunctions->SetKillCommandDelay();
	//vcmpFunctions->SetVehiclesForcedRespawnHeight();
	vcmpFunctions->SetSpawnPlayerPosition(-1482.51f, -1005.18f, 18.5f);
	vcmpFunctions->SetSpawnCameraPosition(-1478.51f, -998.18f, 18.5f);
	vcmpFunctions->SetSpawnCameraLookAt(-1482.51f, -1005.18f, 18.5f);
	vcmpFunctions->SetFallTimer(1);

	LOG_INFO("Applied server settings.");
}

void AddPlayerClasses()
{
	/* Gangs */
	AddPlayerClassConverted(-1, 83, -1169.0f, -615.84f, 11.82f, 134.875f, 32, 21, 25);
	AddPlayerClassConverted(-1, 85, -1196.1f, 101.66f, 11.13f, 233.35f, 32, 21, 25);
	AddPlayerClassConverted(6, 0, 219.0f, -1274.0f, 12.07f, 255.12f, 32, 25, 19);
	AddPlayerClassConverted(6, 95, -405.03f, -565.28f, 19.58f, 295.693f, 23, 21, 26);
	AddPlayerClassConverted(7, 89, -370.89f, -613.07f, 10.36f, 43.5992f, 17, 23, 1);
	AddPlayerClassConverted(1, 87, 75.0f, 1107.0f, 18.75f, 181.75f, 21, 23, 17);
	AddPlayerClassConverted(1, 51, 137.0f, -1231.0f, 31.99f, 0.12f, 21, 25, 18);
	AddPlayerClassConverted(2, 93, -598.17f, 656.0f, 11.07f, 123.117f, 21, 24, 17);
	AddPlayerClassConverted(2, 94, -536.0f, 694.0f, 11.08f, 235.67f, 19, 24, 18);
	/* Law */
	AddPlayerClassConverted(0, 1, -658.0f, 762.0f, 11.6f, 123.117f, 19, 23, 18);
	AddPlayerClassConverted(0, 5, 467.63f, 727.35f, 11.85f, 111.331f, 5, 17, 29);
	AddPlayerClassConverted(4, 97, -871.0f, -682.0f, 11.23f, 317.67f, 26, 24, 20);
	AddPlayerClassConverted(4, 100, -896.0f, -702.0f, 11.19f, 206.67f, 27, 24, 20);
	AddPlayerClassConverted(13, 4, -1770.02f, -249.81f, 18.85f, 234.954f, 26, 25, 17);
	AddPlayerClassConverted(13, 6, -689.44f, 908.41f, 10.92f, 192.946f, 31, 20, 24);
	/* Workers */
	AddPlayerClassConverted(10, 61, 268.11f, -249.57f, 35.88f, 101.208f, 7, 30, 26);
	AddPlayerClassConverted(10, 27, 263.26f, -282.95f, 9.64f, 3.40769f, 30, 19, 18);
	AddPlayerClassConverted(10, 29, -664.0f, -1369.0f, 11.07f, 42.12f, 26, 25, 21);
	/* Business */
	AddPlayerClassConverted(15, 16, -487.36f, 837.44f, 11.51f, 89.9893f, 12, 27, 21);
	AddPlayerClassConverted(15, 68, 157.0f, -1516.0f, 10.99f, 239.12f, 29, 25, 20);
	/* Other */
	AddPlayerClassConverted(9, 13, -1475.49f, -873.71f, 15.27f, 330.144f, 32, 21, 25);
	AddPlayerClassConverted(9, 49, -914.0f, 885.0f, 11.11f, 269.117f, 21, 25, 17);
	AddPlayerClassConverted(5, 14, -652.0f, -1481.0f, 13.23f, 248.67f, 26, 24, 20);
	AddPlayerClassConverted(5, 21, -751.0f, -1586.0f, 18.56f, 339.67f, 27, 24, 21);
	AddPlayerClassConverted(3, 73, 483.68f, -86.07f, 11.48f, 304.379f, 18, 19, 26);
	AddPlayerClassConverted(3, 36, -74.88f, -1532.45f, 12.81f, 191.343f, 6, 31, 15);
	AddPlayerClassConverted(8, 75, 80.48f, -908.85f, 10.8f, 269.678f, 0, 33, 0);
	AddPlayerClassConverted(8, 76, 111.7f, -922.12f, 10.43f, 15.5155f, 0, 33, 0);
	AddPlayerClassConverted(8, 78, 388.0f, -792.0f, 11.07f, 157.12f, 31, 25, 21);
	AddPlayerClassConverted(11, 58, 495.56f, -391.25f, 10.9f, 262.201f, 24, 20, 28);
	AddPlayerClassConverted(11, 65, 624.22f, -231.18f, 23.93f, 180.298f, 15, 4, 22);

	LOG_INFO("Added player classes.");
}

void RegisterPlayerKeyBinds()
{
	RegisterKeyBind(0x73); // 0: VK_F4

	// Vehicle lights manipulation
	RegisterKeyBind(0x4A); // 1: J
	RegisterKeyBind(0x55); // 2: U
	RegisterKeyBind(0x48); // 3: H
	RegisterKeyBind(0x4B); // 4: K
	RegisterKeyBind(0x4E); // 5: N
	RegisterKeyBind(0x4D); // 6: M

	LOG_INFO("Registered player key bindings.");
}

#define INSTANT_HIT 4 // Actual weapon.dat value is not 4 but this seems to work hehe
void ApplyWeaponDataValues()
{
#if 1
	// Bring back death animations removed by AdTec_224 in his 2020 Christmas update
	vcmpFunctions->SetWeaponDataValue(WEAPON_COLT45,           1, INSTANT_HIT);
	vcmpFunctions->SetWeaponDataValue(WEAPON_PYTHON,           1, INSTANT_HIT);
	vcmpFunctions->SetWeaponDataValue(WEAPON_SHOTGUN,          1, INSTANT_HIT);
	vcmpFunctions->SetWeaponDataValue(WEAPON_SPAS12SHOTGUN,    1, INSTANT_HIT);
	vcmpFunctions->SetWeaponDataValue(WEAPON_STUBBYSHOTGUN,    1, INSTANT_HIT);
	vcmpFunctions->SetWeaponDataValue(WEAPON_TEC9,             1, INSTANT_HIT);
	vcmpFunctions->SetWeaponDataValue(WEAPON_UZI,              1, INSTANT_HIT);
	vcmpFunctions->SetWeaponDataValue(WEAPON_INGRAMMAC10,      1, INSTANT_HIT);
	vcmpFunctions->SetWeaponDataValue(WEAPON_MP5,              1, INSTANT_HIT);
	vcmpFunctions->SetWeaponDataValue(WEAPON_M4,               1, INSTANT_HIT);
	vcmpFunctions->SetWeaponDataValue(WEAPON_RUGER,            1, INSTANT_HIT);
	vcmpFunctions->SetWeaponDataValue(WEAPON_SNIPERRIFLE,      1, INSTANT_HIT);
	vcmpFunctions->SetWeaponDataValue(WEAPON_LASERSNIPERRIFLE, 1, INSTANT_HIT);
	vcmpFunctions->SetWeaponDataValue(WEAPON_M60,              1, INSTANT_HIT);
	vcmpFunctions->SetWeaponDataValue(WEAPON_MINIGUN,          1, INSTANT_HIT);
	vcmpFunctions->SetWeaponDataValue(WEAPON_HELICANNON,       1, INSTANT_HIT);
#endif

	// Stubby Shotgun rapid fire like on 0.3z R2
	vcmpFunctions->SetWeaponDataValue(WEAPON_STUBBYSHOTGUN, 19, 56.0);

	LOG_INFO("Applied weapon data values.");
}
#undef INSTANT_HIT

void LoadServerVehicles()
{
	CreateVehicleConverted(191, 338.631f, -237.657f, 29.1708f, 98.9897f, 0, 0);
	CreateVehicleConverted(191, 321.214f, -223.526f, 35.4006f, 239.535f, 0, 0);
	CreateVehicleConverted(191, 323.426f, -278.115f, 35.4035f, 5.3742f, 0, 0);
	CreateVehicleConverted(191, -542.174f, 792.247f, 97.0344f, 336.395f, 0, 0);
	CreateVehicleConverted(191, -1186.48f, 76.4269f, 10.6504f, 52.8653f, 0, 0);
	CreateVehicleConverted(191, 101.311f, -1472.57f, 9.9521f, 275.943f, 0, 0);
	CreateVehicleConverted(191, 100.114f, -1474.99f, 9.9556f, 243.2f, 0, 0);
	CreateVehicleConverted(191, 97.7001f, -1475.96f, 9.9563f, 173.362f, 0, 0);
	CreateVehicleConverted(132, 91.2412f, 242.926f, 21.4487f, 127.179f, 6, 6);
	CreateVehicleConverted(216, -1009.43f, 186.83f, 11.3937f, 351.517f, 6, 76);
	CreateVehicleConverted(216, -994.88f, 193.269f, 11.4204f, 76.9205f, 6, 76);
	CreateVehicleConverted(130, -598.123f, 622.559f, 11.784f, 91.9153f, 18, 74);
	CreateVehicleConverted(223, -631.245f, -1456.95f, 5.869f, 335.98f, 36, 13);
	CreateVehicleConverted(223, -624.045f, -1459.03f, 5.8552f, 314.272f, 36, 13);
	CreateVehicleConverted(166, -616.483f, 651.439f, 10.564f, 348.663f, 14, 75);
	CreateVehicleConverted(166, -611.202f, 651.932f, 10.5676f, 333.879f, 14, 75);
	CreateVehicleConverted(166, -605.156f, 652.468f, 10.5843f, 339.829f, 14, 75);
	CreateVehicleConverted(166, -587.924f, 654.504f, 10.6044f, 336.744f, 14, 75);
	CreateVehicleConverted(166, -582.453f, 655.515f, 10.583f, 327.598f, 14, 75);
	CreateVehicleConverted(193, -577.769f, 650.521f, 10.5597f, 12.5459f, 84, 84);
	CreateVehicleConverted(193, -596.339f, 675.907f, 10.7617f, 142.23f, 7, 7);
	CreateVehicleConverted(156, -665.393f, 805.431f, 11.037f, 179.704f, 46, 1);
	CreateVehicleConverted(156, -665.343f, 783.422f, 11.0371f, 180.083f, 46, 1);
	CreateVehicleConverted(156, -650.455f, 754.226f, 11.2033f, 266.783f, 46, 1);
	CreateVehicleConverted(156, -639.052f, 753.586f, 11.2032f, 266.784f, 46, 1);
	CreateVehicleConverted(156, -600.39f, 807.434f, 11.2114f, 263.846f, 46, 1);
	CreateVehicleConverted(227, -614.193f, 803.907f, 29.666f, 1.2667f, 46, 1);
	CreateVehicleConverted(210, -784.733f, 672.174f, 10.8495f, 89.7786f, 12, 12);
	CreateVehicleConverted(135, -768.061f, 665.682f, 10.9137f, 91.5195f, 2, 0);
	CreateVehicleConverted(210, -774.206f, 995.634f, 10.8461f, 271.163f, 12, 12);
	CreateVehicleConverted(159, -752.838f, 1003.89f, 10.8649f, 359.93f, 3, 3);
	CreateVehicleConverted(174, -780.704f, 1026.57f, 10.9394f, 88.3382f, 61, 0);
	CreateVehicleConverted(130, -650.256f, 920.883f, 11.1857f, 91.0021f, 18, 74);
	CreateVehicleConverted(137, -694.172f, 926.073f, 11.1955f, 268.881f, 3, 1);
	CreateVehicleConverted(137, -751.778f, 927.259f, 11.2812f, 56.655f, 3, 1);
	CreateVehicleConverted(145, -774.461f, 977.628f, 10.8241f, 180.524f, 36, 36);
	CreateVehicleConverted(192, -803.56f, 959.372f, 10.6343f, 271.964f, 68, 78);
	CreateVehicleConverted(192, -715.955f, 1065.16f, 10.5446f, 242.02f, 68, 78);
	CreateVehicleConverted(191, -496.234f, 1208.04f, 7.0726f, 151.617f, 22, 22);
	CreateVehicleConverted(191, -521.599f, 838.325f, 11.127f, 326.867f, 3, 3);
	CreateVehicleConverted(132, -392.53f, 894.877f, 10.6133f, 339.786f, 6, 6);
	CreateVehicleConverted(132, -528.618f, 1203.79f, 7.2948f, 330.534f, 10, 10);
	CreateVehicleConverted(191, -447.522f, 1203.17f, 9.2052f, 270.853f, 2, 2);
	CreateVehicleConverted(174, -448.761f, 1185.04f, 9.5395f, 93.0431f, 41, 0);
	CreateVehicleConverted(149, -594.983f, 1346.09f, 11.5229f, 114.805f, 47, 76);
	CreateVehicleConverted(191, -822.901f, 1310.81f, 11.1059f, 159.927f, 2, 2);
	CreateVehicleConverted(234, -1476.84f, 1047.78f, 264.145f, 217.41f, -1, -1);
	CreateVehicleConverted(234, -1347.24f, 1055.65f, 264.051f, 156.266f, -1, -1);
	CreateVehicleConverted(234, -1279.84f, 993.228f, 262.895f, 90.2378f, -1, -1);
	CreateVehicleConverted(234, -1351.72f, 934.143f, 262.035f, 14.632f, -1, -1);
	CreateVehicleConverted(234, -1515.29f, 983.094f, 263.133f, 282.884f, -1, -1);
	CreateVehicleConverted(198, -1346.6f, 1448.26f, 299.148f, 321.854f, 46, 46);
	CreateVehicleConverted(198, -1311.73f, 1446.49f, 298.847f, 49.8741f, 46, 46);
	CreateVehicleConverted(198, -1323.52f, 1439.15f, 298.848f, 9.8079f, 53, 53);
	CreateVehicleConverted(198, -1296.25f, 1458.14f, 298.847f, 77.246f, 53, 53);
	CreateVehicleConverted(198, -1421.07f, 1488.87f, 302.15f, 73.6359f, 53, 53);
	CreateVehicleConverted(217, -1127.07f, 1511.97f, 11.9682f, 357.727f, 1, 42);
	CreateVehicleConverted(173, -985.412f, 1344.16f, 11.7257f, 47.3206f, 93, 77);
	CreateVehicleConverted(201, -918.659f, 1130.16f, 10.9791f, 129.144f, 13, 13);
	CreateVehicleConverted(146, -782.406f, 1116.97f, 10.0661f, 0.3381f, 1, 3);
	CreateVehicleConverted(146, -771.057f, 1154.98f, 12.6235f, 180.704f, 1, 3);
	CreateVehicleConverted(132, -756.014f, 1074.74f, 9.2508f, 91.9495f, 35, 35);
	CreateVehicleConverted(191, 96.4878f, 1090.16f, 16.0475f, 211.527f, 48, 48);
	CreateVehicleConverted(179, 48.7824f, 1100.71f, 17.2732f, 182.732f, 16, 74);
	CreateVehicleConverted(179, -4.4181f, 1147.71f, 19.4285f, 205.163f, 16, 74);
	CreateVehicleConverted(179, 18.531f, 1140.25f, 19.6552f, 124.735f, 16, 74);
	CreateVehicleConverted(190, -142.066f, 1022.33f, 7.5074f, 8.5241f, 1, 90);
	CreateVehicleConverted(205, 50.4374f, 1174.93f, 20.6586f, 173.04f, 41, 29);
	CreateVehicleConverted(205, 334.107f, 1201.5f, 17.1962f, 268.005f, 33, 0);
	CreateVehicleConverted(204, 395.38f, 989.438f, 12.1038f, 245.003f, 17, 17);
	CreateVehicleConverted(132, 287.044f, 1037.1f, 13.2244f, 11.1845f, 33, 33);
	CreateVehicleConverted(230, 208.615f, 1229.46f, 17.4755f, 295.151f, 48, 65);
	CreateVehicleConverted(230, -1106.85f, 292.971f, 12.3273f, 271.993f, 48, 65);
	CreateVehicleConverted(216, -1002.61f, 206.024f, 11.4072f, 174.931f, 6, 76);
	CreateVehicleConverted(138, -1261.37f, 115.724f, 12.0178f, 172.456f, 1, 75);
	CreateVehicleConverted(205, -1107.22f, -198.083f, 11.1751f, 90.1365f, 9, 39);
	CreateVehicleConverted(158, -920.455f, -306.06f, 13.5878f, 264.184f, 4, 75);
	CreateVehicleConverted(206, -951.94f, -378.04f, 10.9365f, 276.512f, 61, 39);
	CreateVehicleConverted(206, -891.457f, -700.58f, 10.9547f, 37.6183f, 61, 39);
	CreateVehicleConverted(236, -863.274f, -666.158f, 11.0304f, 186.496f, 3, 3);
	CreateVehicleConverted(236, -855.596f, -666.056f, 10.9932f, 183.212f, 7, 7);
	CreateVehicleConverted(236, -851.5f, -665.655f, 10.974f, 185.745f, 76, 76);
	CreateVehicleConverted(236, -845.219f, -675.194f, 10.9438f, 97.351f, 6, 6);
	CreateVehicleConverted(236, -844.904f, -679.493f, 10.942f, 98.8294f, 52, 52);
	CreateVehicleConverted(175, -846.857f, -909.441f, 10.9547f, 319.296f, 42, 42);
	CreateVehicleConverted(141, -973.822f, -831.947f, 6.4925f, 91.7754f, 11, 11);
	CreateVehicleConverted(132, -1017.5f, -861.617f, 12.8358f, 213.016f, 6, 6);
	CreateVehicleConverted(191, -1015.76f, -859.233f, 17.4827f, 191.668f, 22, 22);
	CreateVehicleConverted(191, -1019.62f, -858.159f, 17.481f, 184.176f, 2, 2);
	CreateVehicleConverted(175, -979.884f, -1169.09f, 14.7222f, 92.234f, 53, 53);
	CreateVehicleConverted(144, -1008.84f, -1407.38f, 11.8616f, 252.094f, 3, 3);
	CreateVehicleConverted(191, -697.803f, -1522.65f, 12.1532f, 68.84f, 3, 3);
	CreateVehicleConverted(226, -731.205f, -1503.14f, 11.2021f, 265.544f, 12, 1);
	CreateVehicleConverted(226, -720.915f, -1553.45f, 12.2698f, 338.707f, 12, 1);
	CreateVehicleConverted(226, -696.187f, -1502.07f, 11.7049f, 357.985f, 12, 1);
	CreateVehicleConverted(217, -686.553f, -1567.77f, 12.5295f, 247.837f, 1, 57);
	CreateVehicleConverted(223, -588.498f, -1511.88f, 5.8423f, 252.785f, 36, 13);
	CreateVehicleConverted(223, -583.687f, -1502.56f, 5.798f, 240.52f, 36, 13);
	CreateVehicleConverted(136, -389.612f, -1726.29f, 6.7915f, 3.0873f, 1, 1);
	CreateVehicleConverted(136, -397.646f, -1342.79f, 6.6525f, 354.652f, 1, 1);
	CreateVehicleConverted(223, -374.661f, -659.958f, 5.683f, 91.7661f, 36, 13);
	CreateVehicleConverted(214, -650.985f, -263.846f, 6.7326f, 306.948f, 50, 32);
	CreateVehicleConverted(136, -512.771f, -226.507f, 6.7797f, 356.746f, 1, 1);
	CreateVehicleConverted(136, -535.441f, -227.172f, 6.6767f, 337.75f, 1, 1);
	CreateVehicleConverted(190, -372.265f, -216.477f, 7.3608f, 295.088f, 1, 35);
	CreateVehicleConverted(190, 604.789f, -1706.51f, 7.5829f, 332.839f, 1, 60);
	CreateVehicleConverted(190, 583.68f, -1760.78f, 7.2956f, 313.262f, 1, 46);
	CreateVehicleConverted(190, 603.453f, -1774.81f, 7.4699f, 205.477f, 1, 14);
	CreateVehicleConverted(190, -1259.03f, -1414.7f, 7.4179f, 60.5551f, 1, 50);
	CreateVehicleConverted(160, -1199.06f, -1382.24f, 5.6341f, 152.587f, 46, 1);
	CreateVehicleConverted(160, -1213.49f, -1382.66f, 5.585f, 151.375f, 46, 1);
	CreateVehicleConverted(132, -651.976f, -513.155f, 10.1559f, 111.167f, 6, 6);
	CreateVehicleConverted(132, -355.983f, -530.741f, 12.5118f, 1.3028f, 61, 0);
	CreateVehicleConverted(132, -362.514f, -528.351f, 12.5124f, 2.4941f, 61, 0);
	CreateVehicleConverted(174, -393.324f, -523.296f, 12.6169f, 356.363f, 61, 0);
	CreateVehicleConverted(174, -398.352f, -520.817f, 12.6268f, 359.515f, 61, 0);
	CreateVehicleConverted(174, -406.898f, -520.375f, 12.6289f, 3.5854f, 61, 0);
	CreateVehicleConverted(217, -391.816f, -573.838f, 40.0296f, 270.212f, 61, 0);
	CreateVehicleConverted(156, 369.472f, -523.624f, 12.1027f, 319.971f, 46, 1);
	CreateVehicleConverted(156, 352.913f, -509.627f, 12.0988f, 320.719f, 46, 1);
	CreateVehicleConverted(198, 167.021f, -1504.32f, 10.6981f, 195.115f, 46, 46);
	CreateVehicleConverted(198, 161.769f, -1505.69f, 10.6334f, 260.147f, 53, 53);
	CreateVehicleConverted(198, 150.855f, -1525.28f, 10.585f, 209.539f, 3, 3);
	CreateVehicleConverted(217, -71.3746f, -1606.82f, 12.1979f, 268.902f, 1, 42);
	CreateVehicleConverted(191, -242.645f, -1347.88f, 7.6379f, 287.681f, 2, 2);
	CreateVehicleConverted(193, -254.749f, -1231.74f, 7.6065f, 82.8703f, 84, 84);
	CreateVehicleConverted(210, -150.967f, -1427.3f, 3.7353f, 287.189f, 12, 12);
	CreateVehicleConverted(193, -159.862f, -1352.54f, 9.9567f, 88.3373f, 84, 84);
	CreateVehicleConverted(209, -107.298f, -1204.99f, 10.2545f, 314.11f, 15, 32);
	CreateVehicleConverted(167, -5.2635f, -1231.67f, 10.5564f, 3.0305f, 75, 79);
	CreateVehicleConverted(132, 139.582f, -1104.45f, 10.1935f, 87.3026f, 10, 10);
	CreateVehicleConverted(142, 125.352f, -1104.87f, 9.9718f, 178.602f, 1, 1);
	CreateVehicleConverted(209, 55.1483f, -1077.75f, 10.2544f, 179.097f, 15, 32);
	CreateVehicleConverted(191, -53.615f, -998.663f, 9.9737f, 92.8012f, 48, 48);
	CreateVehicleConverted(198, -38.4061f, -1015.35f, 10.0968f, 359.981f, 6, 6);
	CreateVehicleConverted(205, -9.5104f, -992.97f, 10.1978f, 354.585f, 17, 1);
	CreateVehicleConverted(230, 37.5689f, -1003.98f, 10.5291f, 271.482f, 48, 65);
	CreateVehicleConverted(191, -7.697f, -951.476f, 21.2936f, 2.1346f, 51, 51);
	CreateVehicleConverted(193, -8.3562f, -927.712f, 21.2671f, 181.712f, 7, 7);
	CreateVehicleConverted(146, -118.707f, -922.149f, 10.6754f, 102.632f, 1, 3);
	CreateVehicleConverted(205, 273.276f, -873.096f, 9.9347f, 62.8151f, 21, 1);
	CreateVehicleConverted(132, 532.169f, -156.997f, 13.379f, 97.735f, 33, 33);
	CreateVehicleConverted(145, 475.092f, -42.7295f, 9.8901f, 357.902f, 36, 36);
	CreateVehicleConverted(191, 455.083f, -3.7197f, 10.4825f, 81.7555f, 13, 13);
	CreateVehicleConverted(174, 525.09f, 192.184f, 14.3481f, 179.236f, 11, 0);
	CreateVehicleConverted(174, 297.684f, 460.354f, 9.9776f, 249.59f, 41, 0);
	CreateVehicleConverted(136, 329.692f, 578.82f, 6.65f, 0.0177f, 1, 1);
	CreateVehicleConverted(132, 437.456f, 539.099f, 11.3912f, 347.38f, 8, 8);
	CreateVehicleConverted(146, 456.351f, 718.717f, 11.6164f, 266.721f, 1, 3);
	CreateVehicleConverted(156, 494.057f, 503.613f, 11.2556f, 182.562f, 46, 1);
	CreateVehicleConverted(156, 520.581f, 502.576f, 10.852f, 176.766f, 46, 1);
	CreateVehicleConverted(156, 490.366f, 521.435f, 11.3487f, 89.2153f, 46, 1);
	CreateVehicleConverted(132, 144.592f, -1148.98f, 17.5309f, 179.222f, 6, 6);
	CreateVehicleConverted(159, 144.26f, -1230.7f, 24.3226f, 0.7343f, 3, 3);
	CreateVehicleConverted(205, 128.049f, -1177.09f, 31.0443f, 2.2424f, 33, 0);
	CreateVehicleConverted(191, 110.013f, -1148.52f, 30.8348f, 359.913f, 3, 3);
	CreateVehicleConverted(142, 128.842f, -1216.11f, 30.8201f, 359.159f, 1, 1);
	CreateVehicleConverted(191, -1151.81f, -945.64f, 14.3883f, 272.718f, 38, 38);
	CreateVehicleConverted(205, -1132.13f, -926.501f, 14.6029f, 270.214f, 37, 0);
	CreateVehicleConverted(132, -1142.17f, -977.657f, 14.6181f, 91.6233f, 10, 10);
	CreateVehicleConverted(193, -1142.3f, -1027.44f, 14.361f, 85.6886f, 84, 84);
	CreateVehicleConverted(145, -1152.01f, -1014.87f, 14.641f, 269.624f, 36, 36);
	CreateVehicleConverted(218, -1369.51f, -1255.63f, 18.1927f, 36.6048f, 1, 2);
	CreateVehicleConverted(145, -1681.8f, -645.221f, 14.6583f, 359.939f, 52, 52);
	CreateVehicleConverted(191, -1627.29f, -623.55f, 14.4104f, 171.675f, 2, 2);
	CreateVehicleConverted(191, -1579.29f, -613.031f, 14.3933f, 359.906f, 3, 3);
	CreateVehicleConverted(163, -1745.64f, -212.073f, 15.265f, 269.79f, 43, 0);
	CreateVehicleConverted(163, -1704.98f, -215.96f, 15.265f, 179.88f, 43, 0);
	CreateVehicleConverted(155, -1661.2f, -225.97f, 14.8505f, 83.3181f, 40, 44);
	CreateVehicleConverted(153, -874.241f, -565.309f, 11.1761f, 186.567f, 1, 56);
	CreateVehicleConverted(147, -758.978f, 821.387f, 10.9881f, 180.426f, 71, 73);
	CreateVehicleConverted(147, -800.344f, 820.125f, 10.9879f, 358.337f, 71, 73);
	CreateVehicleConverted(220, -829.34f, 836.506f, 11.1657f, 269.228f, 6, 6);
	CreateVehicleConverted(223, -605.875f, -1466.15f, 5.9455f, 313.089f, 36, 13);
	CreateVehicleConverted(223, -600.969f, -1468.38f, 5.9371f, 317.142f, 36, 13);
	CreateVehicleConverted(141, 496.969f, -392.377f, 10.6371f, 317.142f, 4, 1);
	CreateVehicleConverted(145, 328.969f, -919.377f, 10.9071f, 334.142f, 1, 1);
	CreateVehicleConverted(142, 471.969f, -675.377f, 10.6671f, 155.141f, 1, 1);
	CreateVehicleConverted(168, 450.969f, -648.377f, 10.6671f, 155.141f, 61, 1);

	LOG_INFO("Loaded server vehicles.");
}

void LoadServerCheckpoints()
{
	// Interiors from 0.3z R2


	//LOG_INFO("Loaded server checkpoints.");
}

void AddPlayerCommands()
{
	playerCmdManager->Add(PlayerCmd_Cmds, PLAYER_CMD_FLAG_NONE, nullptr, 5, "cmds", "cmd", "commands", "command", "help");
	playerCmdManager->Add(PlayerCmd_Credits, PLAYER_CMD_FLAG_NONE, nullptr, 4, "credits", "server", "script", "info");
	playerCmdManager->Add(PlayerCmd_Me, PLAYER_CMD_FLAG_NONE, "s:action", 1, "me");
	playerCmdManager->Add(PlayerCmd_Pos, PLAYER_CMD_FLAG_SPAWNED, nullptr, 1, "pos");
	playerCmdManager->Add(PlayerCmd_Spree, PLAYER_CMD_FLAG_NONE, nullptr, 1, "spree");
	playerCmdManager->Add(PlayerCmd_Heal, PLAYER_CMD_FLAG_SPAWNED | PLAYER_CMD_FLAG_ALIVE | PLAYER_CMD_FLAG_STILL, nullptr, 1, "heal");
	playerCmdManager->Add(PlayerCmd_Fix, PLAYER_CMD_FLAG_SPAWNED | PLAYER_CMD_FLAG_ALIVE | PLAYER_CMD_FLAG_IN_VEHICLE | PLAYER_CMD_FLAG_STILL, nullptr, 2, "fix", "repair");
	playerCmdManager->Add(PlayerCmd_Disarm, PLAYER_CMD_FLAG_SPAWNED | PLAYER_CMD_FLAG_ALIVE, "s:weapon list/all", 1, "disarm");
	playerCmdManager->Add(PlayerCmd_Eject, PLAYER_CMD_FLAG_SPAWNED | PLAYER_CMD_FLAG_ALIVE | PLAYER_CMD_FLAG_IN_VEHICLE, nullptr, 1, "eject");
	playerCmdManager->Add(PlayerCmd_Wep, PLAYER_CMD_FLAG_SPAWNED | PLAYER_CMD_FLAG_ALIVE, "s:weapon list", 5, "wep", "we", "weps", "weapon", "weapons");
	playerCmdManager->Add(PlayerCmd_SpawnWep, PLAYER_CMD_FLAG_NONE, "s:weapon list/clear", 5, "spawnwep", "spawnwe", "spawnweps", "spawnweapon", "spawnweapons");
	//playerCmdManager->

	LOG_INFO("Added player commands.");
}

void LoadServerTimers()
{
	timerManager->New(nullptr, TimerCallback_DynamicWeatherChange, 0.0f /* Immediate call */);
	timerManager->New(nullptr, TimerCallback_DisplayHintMessage, (float)MINUTES_TO_SECONDS(1));
	timerManager->New(nullptr, TimerCallback_PlayerDataCleanup, (float)MINUTES_TO_SECONDS(10));

	LOG_INFO("Loaded server timers.");
}
