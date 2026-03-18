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

#include <util/vcmp.hpp>
#include <util/string.hpp>

// -----------------------------------------------------------------------------

static constexpr WeaponInfo weaponsInfo[] =
{
	{"fist",             "Fist",               WEAPON_MODEL_NONE,             WEAPON_FIST,             WEAPON_SLOT_UNARMED},
	{"brassknuckle",     "Brass Knuckle",      WEAPON_MODEL_BRASSKNUCKLE,     WEAPON_BRASSKNUCKLE,     WEAPON_SLOT_UNARMED},
	{"screwdriver",      "Screwdriver",        WEAPON_MODEL_SCREWDRIVER,      WEAPON_SCREWDRIVER,      WEAPON_SLOT_MELEE},
	{"golfclub",         "Golf Club",          WEAPON_MODEL_GOLFCLUB,         WEAPON_GOLFCLUB,         WEAPON_SLOT_MELEE},
	{"nightstick",       "Nightstick",         WEAPON_MODEL_NIGHTSTICK,       WEAPON_NIGHTSTICK,       WEAPON_SLOT_MELEE},
	{"knife",            "Knife",              WEAPON_MODEL_KNIFE,            WEAPON_KNIFE,            WEAPON_SLOT_MELEE},
	{"baseballbat",      "Baseball Bat",       WEAPON_MODEL_BASEBALLBAT,      WEAPON_BASEBALLBAT,      WEAPON_SLOT_MELEE},
	{"hammer",           "Hammer",             WEAPON_MODEL_HAMMER,           WEAPON_HAMMER,           WEAPON_SLOT_MELEE},
	{"cleaver",          "Cleaver",            WEAPON_MODEL_CLEAVER,          WEAPON_CLEAVER,          WEAPON_SLOT_MELEE},
	{"machete",          "Machete",            WEAPON_MODEL_MACHETE,          WEAPON_MACHETE,          WEAPON_SLOT_MELEE},
	{"katana",           "Katana",             WEAPON_MODEL_KATANA,           WEAPON_KATANA,           WEAPON_SLOT_MELEE},
	{"chainsaw",         "Chainsaw",           WEAPON_MODEL_CHAINSAW,         WEAPON_CHAINSAW,         WEAPON_SLOT_MELEE},
	{"grenade",          "Grenade",            WEAPON_MODEL_GRENADE,          WEAPON_GRENADE,          WEAPON_SLOT_THROWABLE},
	{"remotegrenade",    "Remote Grenade",     WEAPON_MODEL_REMOTEGRENADE,    WEAPON_REMOTEGRENADE,    WEAPON_SLOT_THROWABLE},
	{"teargas",          "Tear Gas",           WEAPON_MODEL_TEARGAS,          WEAPON_TEARGAS,          WEAPON_SLOT_THROWABLE},
	{"molotovcocktail",  "Molotov Cocktail",   WEAPON_MODEL_MOLOTOVCOCKTAIL,  WEAPON_MOLOTOVCOCKTAIL,  WEAPON_SLOT_THROWABLE},
	{"missile",          "Missile",            WEAPON_MODEL_MISSILE,          WEAPON_MISSILE,          WEAPON_SLOT_THROWABLE},
	{"colt45",           "Colt .45",           WEAPON_MODEL_COLT45,           WEAPON_COLT45,           WEAPON_SLOT_HANDGUN},
	{"python",           "Python",             WEAPON_MODEL_PYTHON,           WEAPON_PYTHON,           WEAPON_SLOT_HANDGUN},
	{"shotgun",          "Shotgun",            WEAPON_MODEL_SHOTGUN,          WEAPON_SHOTGUN,          WEAPON_SLOT_SHOTGUN},
	{"spas12shotgun",    "SPAS-12 Shotgun",    WEAPON_MODEL_SPAS12SHOTGUN,    WEAPON_SPAS12SHOTGUN,    WEAPON_SLOT_SHOTGUN},
	{"stubbyshotgun",    "Stubby Shotgun",     WEAPON_MODEL_STUBBYSHOTGUN,    WEAPON_STUBBYSHOTGUN,    WEAPON_SLOT_SHOTGUN},
	{"tec9",             "TEC-9",              WEAPON_MODEL_TEC9,             WEAPON_TEC9,             WEAPON_SLOT_SUBMACHINE},
	{"uzi",              "Uzi",                WEAPON_MODEL_UZI,              WEAPON_UZI,              WEAPON_SLOT_SUBMACHINE},
	{"ingrammac10",      "Ingram MAC-10",      WEAPON_MODEL_INGRAMMAC10,      WEAPON_INGRAMMAC10,      WEAPON_SLOT_SUBMACHINE},
	{"mp5",              "MP5",                WEAPON_MODEL_MP5,              WEAPON_MP5,              WEAPON_SLOT_SUBMACHINE},
	{"m4",               "M4",                 WEAPON_MODEL_M4,               WEAPON_M4,               WEAPON_SLOT_ASSAULTRIFLE},
	{"ruger",            "Ruger",              WEAPON_MODEL_RUGER,            WEAPON_RUGER,            WEAPON_SLOT_ASSAULTRIFLE},
	{"sniperrifle",      "Sniper Rifle",       WEAPON_MODEL_SNIPERRIFLE,      WEAPON_SNIPERRIFLE,      WEAPON_SLOT_SNIPERRIFLE},
	{"lasersniperrifle", "Laser Sniper Rifle", WEAPON_MODEL_LASERSNIPERRIFLE, WEAPON_LASERSNIPERRIFLE, WEAPON_SLOT_SNIPERRIFLE},
	{"rocketlauncher",   "Rocket Launcher",    WEAPON_MODEL_ROCKETLAUNCHER,   WEAPON_ROCKETLAUNCHER,   WEAPON_SLOT_HEAVY},
	{"flamethrower",     "Flamethrower",       WEAPON_MODEL_FLAMETHROWER,     WEAPON_FLAMETHROWER,     WEAPON_SLOT_HEAVY},
	{"m60",              "M60",                WEAPON_MODEL_M60,              WEAPON_M60,              WEAPON_SLOT_HEAVY},
	{"minigun",          "Minigun",            WEAPON_MODEL_MINIGUN,          WEAPON_MINIGUN,          WEAPON_SLOT_HEAVY},
	{"explosion1",       "Explosion",          WEAPON_MODEL_NONE,             WEAPON_EXPLOSION1,       WEAPON_SLOT_NONE},
	{"explosion2",       "Explosion",          WEAPON_MODEL_NONE,             WEAPON_EXPLOSION2,       WEAPON_SLOT_NONE},
	{"explosion3",       "Explosion",          WEAPON_MODEL_NONE,             WEAPON_EXPLOSION3,       WEAPON_SLOT_NONE},
	{"helicannon",       "Helicannon",         WEAPON_MODEL_NONE,             WEAPON_HELICANNON,       WEAPON_SLOT_NONE},
	{"camera",           "Camera",             WEAPON_MODEL_CAMERA,           WEAPON_CAMERA,           WEAPON_SLOT_NONE},
	{"vehicle",          "Vehicle",            WEAPON_MODEL_NONE,             WEAPON_VEHICLE,          WEAPON_SLOT_NONE},
	{"driveby",          "Drive-By",           WEAPON_MODEL_NONE,             WEAPON_DRIVEBY,          WEAPON_SLOT_SUBMACHINE},
	{"drown",            "Drown",              WEAPON_MODEL_NONE,             WEAPON_DROWN,            WEAPON_SLOT_NONE},
	{"fall",             "Fall",               WEAPON_MODEL_NONE,             WEAPON_FALL,             WEAPON_SLOT_NONE},
	{"suicide",          "Suicide",            WEAPON_MODEL_NONE,             WEAPON_SUICIDE,          WEAPON_SLOT_NONE},
	// FALLBACK WEAPON
	{"unknown",          "Unknown",            WEAPON_MODEL_NONE,             WEAPON_NONE,             WEAPON_SLOT_NONE}
};

static constexpr VehicleInfo vehiclesInfo[] =
{
	{"landstalker",      "Landstalker",         VEHICLE_LANDSTALKER},
	{"idaho",            "Idaho",               VEHICLE_IDAHO},
	{"stinger",          "Stinger",             VEHICLE_STINGER},
	{"linerunner",       "Linerunner",          VEHICLE_LINERUNNER},
	{"perennial",        "Perennial",           VEHICLE_PERENNIAL},
	{"sentinel",         "Sentinel",            VEHICLE_SENTINEL},
	{"rio",              "Rio",                 VEHICLE_RIO},
	{"firetruck",        "Firetruck",           VEHICLE_FIRETRUCK},
	{"trashmaster",      "Trashmaster",         VEHICLE_TRASHMASTER},
	{"stretch",          "Stretch",             VEHICLE_STRETCH},
	{"manana",           "Manana",              VEHICLE_MANANA},
	{"infernus",         "Infernus",            VEHICLE_INFERNUS},
	{"voodoo",           "Voodoo",              VEHICLE_VOODOO},
	{"pony",             "Pony",                VEHICLE_PONY},
	{"mule",             "Mule",                VEHICLE_MULE},
	{"cheetah",          "Cheetah",             VEHICLE_CHEETAH},
	{"ambulance",        "Ambulance",           VEHICLE_AMBULANCE},
	{"fbiwashington",    "FBI Washington",      VEHICLE_FBIWASHINGTON},
	{"moonbeam",         "Moonbeam",            VEHICLE_MOONBEAM},
	{"esperanto",        "Esperanto",           VEHICLE_ESPERANTO},
	{"taxi",             "Taxi",                VEHICLE_TAXI},
	{"washington",       "Washington",          VEHICLE_WASHINGTON},
	{"bobcat",           "Bobcat",              VEHICLE_BOBCAT},
	{"mrwhoopee",        "Mr. Whoopee",         VEHICLE_MRWHOOPEE},
	{"bfinjection",      "BF Injection",        VEHICLE_BFINJECTION},
	{"hunter",           "Hunter",              VEHICLE_HUNTER},
	{"police",           "Police",              VEHICLE_POLICE},
	{"enforcer",         "Enforcer",            VEHICLE_ENFORCER},
	{"securicar",        "Securicar",           VEHICLE_SECURICAR},
	{"banshee",          "Banshee",             VEHICLE_BANSHEE},
	{"predator",         "Predator",            VEHICLE_PREDATOR},
	{"bus",              "Bus",                 VEHICLE_BUS},
	{"rhino",            "Rhino",               VEHICLE_RHINO},
	{"barracksol",       "Barracks OL",         VEHICLE_BARRACKSOL},
	{"cubanhermes",      "Cuban Hermes",        VEHICLE_CUBANHERMES},
	{"angel",            "Angel",               VEHICLE_ANGEL},
	{"coach",            "Coach",               VEHICLE_COACH},
	{"cabbie",           "Cabbie",              VEHICLE_CABBIE},
	{"stallion",         "Stallion",            VEHICLE_STALLION},
	{"rumpo",            "Rumpo",               VEHICLE_RUMPO},
	{"rcbandit",         "RC Bandit",           VEHICLE_RCBANDIT},
	{"romeroshearse",    "Romero's Hearse",     VEHICLE_ROMEROSHEARSE},
	{"packer",           "Packer",              VEHICLE_PACKER},
	{"sentinelxs",       "Sentinel XS",         VEHICLE_SENTINELXS},
	{"admiral",          "Admiral",             VEHICLE_ADMIRAL},
	{"squalo",           "Squalo",              VEHICLE_SQUALO},
	{"seasparrow",       "Sea Sparrow",         VEHICLE_SEASPARROW},
	{"pizzaboy",         "Pizza Boy",           VEHICLE_PIZZABOY},
	{"gangburrito",      "Gang Burrito",        VEHICLE_GANGBURRITO},
	{"speeder",          "Speeder",             VEHICLE_SPEEDER},
	{"reefer",           "Reefer",              VEHICLE_REEFER},
	{"tropic",           "Tropic",              VEHICLE_TROPIC},
	{"flatbed",          "Flatbed",             VEHICLE_FLATBED},
	{"yankee",           "Yankee",              VEHICLE_YANKEE},
	{"caddy",            "Caddy",               VEHICLE_CADDY},
	{"zebracab",         "Zebra Cab",           VEHICLE_ZEBRACAB},
	{"topfun",           "Top Fun",             VEHICLE_TOPFUN},
	{"skimmer",          "Skimmer",             VEHICLE_SKIMMER},
	{"pcj600",           "PCJ-600",             VEHICLE_PCJ600},
	{"faggio",           "Faggio",              VEHICLE_FAGGIO},
	{"freeway",          "Freeway",             VEHICLE_FREEWAY},
	{"rcbaron",          "RC Baron",            VEHICLE_RCBARON},
	{"rcraider",         "RC Raider",           VEHICLE_RCRAIDER},
	{"glendale",         "Glendale",            VEHICLE_GLENDALE},
	{"oceanic",          "Oceanic",             VEHICLE_OCEANIC},
	{"sanchez",          "Sanchez",             VEHICLE_SANCHEZ},
	{"sparrow",          "Sparrow",             VEHICLE_SPARROW},
	{"patriot",          "Patriot",             VEHICLE_PATRIOT},
	{"lovefist",         "Love Fist",           VEHICLE_LOVEFIST},
	{"coastguard",       "Coast Guard",         VEHICLE_COASTGUARD},
	{"dinghy",           "Dinghy",              VEHICLE_DINGHY},
	{"hermes",           "Hermes",              VEHICLE_HERMES},
	{"sabre",            "Sabre",               VEHICLE_SABRE},
	{"sabreturbo",       "Sabre Turbo",         VEHICLE_SABRETURBO},
	{"phoenix",          "Phoenix",             VEHICLE_PHOENIX},
	{"walton",           "Walton",              VEHICLE_WALTON},
	{"regina",           "Regina",              VEHICLE_REGINA},
	{"comet",            "Comet",               VEHICLE_COMET},
	{"deluxo",           "Deluxo",              VEHICLE_DELUXO},
	{"burrito",          "Burrito",             VEHICLE_BURRITO},
	{"spandexpress",     "Spand Express",       VEHICLE_SPANDEXPRESS},
	{"marquis",          "Marquis",             VEHICLE_MARQUIS},
	{"baggagehandler",   "Baggage Handler",     VEHICLE_BAGGAGEHANDLER},
	{"kaufmancab",       "Kaufman Cab",         VEHICLE_KAUFMANCAB},
	{"maverick",         "Maverick",            VEHICLE_MAVERICK},
	{"vcnmaverick",      "VCN Maverick",        VEHICLE_VCNMAVERICK},
	{"rancher",          "Rancher",             VEHICLE_RANCHER},
	{"fbirancher",       "FBI Rancher",         VEHICLE_FBIRANCHER},
	{"virgo",            "Virgo",               VEHICLE_VIRGO},
	{"greenwood",        "Greenwood",           VEHICLE_GREENWOOD},
	{"cubanjetmax",      "Cuban Jetmax",        VEHICLE_CUBANJETMAX},
	{"hotringracer1",    "Hotring Racer #1",    VEHICLE_HOTRINGRACER1},
	{"sandking",         "Sandking",            VEHICLE_SANDKING},
	{"blistacompact",    "Blista Compact",      VEHICLE_BLISTACOMPACT},
	{"policemaverick",   "Police Maverick",     VEHICLE_POLICEMAVERICK},
	{"boxville",         "Boxville",            VEHICLE_BOXVILLE},
	{"benson",           "Benson",              VEHICLE_BENSON},
	{"mesagrande",       "Mesa Grande",         VEHICLE_MESAGRANDE},
	{"rcgoblin",         "RC Goblin",           VEHICLE_RCGOBLIN},
	{"hotringracer2",    "Hotring Racer #2",    VEHICLE_HOTRINGRACER2},
	{"hotringracer3",    "Hotring Racer #3",    VEHICLE_HOTRINGRACER3},
	{"bloodringbanger1", "Bloodring Banger #1", VEHICLE_BLOODRINGBANGER1},
	{"bloodringbanger2", "Bloodring Banger #2", VEHICLE_BLOODRINGBANGER2},
	{"vcpdcheetah",      "VCPD Cheetah",        VEHICLE_VCPDCHEETAH},
	// FALLBACK VEHICLE
	{"unknown",          "Unknown",             VEHICLE_NONE}
};

const WeaponInfo& FindWeapon(int32_t weaponId)
{
	for (const WeaponInfo& weaponInfo : weaponsInfo)
	{
		if (weaponId == weaponInfo.id)
		{
			return weaponInfo;
		}
	}
	return weaponsInfo[GetArraySize(weaponsInfo) - 1];
}

const WeaponInfo& FindWeapon(const char* weaponName)
{
	if (!*weaponName) { return weaponsInfo[GetArraySize(weaponsInfo) - 1]; }

	for (const WeaponInfo& weaponInfo : weaponsInfo)
	{
		if (StrCaseStr(weaponInfo.keyword, weaponName))
		{
			return weaponInfo;
		}
	}
	return weaponsInfo[GetArraySize(weaponsInfo) - 1];
}

const VehicleInfo& FindVehicle(int32_t modelId)
{
	for (const VehicleInfo& vehicleInfo : vehiclesInfo)
	{
		if (modelId == vehicleInfo.modelId)
		{
			return vehicleInfo;
		}
	}
	return vehiclesInfo[GetArraySize(vehiclesInfo) - 1];
}

const VehicleInfo& FindVehicle(const char* vehicleName)
{
	if (!*vehicleName) { return vehiclesInfo[GetArraySize(vehiclesInfo) - 1]; }

	for (const VehicleInfo& vehicleInfo : vehiclesInfo)
	{
		if (StrCaseStr(vehicleInfo.keyword, vehicleName))
		{
			return vehicleInfo;
		}
	}
	return vehiclesInfo[GetArraySize(vehiclesInfo) - 1];
}

// -----------------------------------------------------------------------------

//const char* vcmpErrorToString(vcmpError x)
//{
//	switch (x)
//	{
//	case vcmpErrorNone:
//		return "vcmpErrorNone";
//	case vcmpErrorNoSuchEntity:
//		return "vcmpErrorNoSuchEntity";
//	case vcmpErrorBufferTooSmall:
//		return "vcmpErrorBufferTooSmall";
//	case vcmpErrorTooLargeInput:
//		return "vcmpErrorTooLargeInput";
//	case vcmpErrorArgumentOutOfBounds:
//		return "vcmpErrorArgumentOutOfBounds";
//	case vcmpErrorNullArgument:
//		return "vcmpErrorNullArgument";
//	case vcmpErrorPoolExhausted:
//		return "vcmpErrorPoolExhausted";
//	case vcmpErrorInvalidName:
//		return "vcmpErrorInvalidName";
//	case vcmpErrorRequestDenied:
//		return "vcmpErrorRequestDenied";
//	default:
//		return "unknown";
//	}
//}

const char* vcmpDisconnectReasonToString(vcmpDisconnectReason x)
{
	switch (x)
	{
	case vcmpDisconnectReasonTimeout:
		return "vcmpDisconnectReasonTimeout";
	case vcmpDisconnectReasonQuit:
		return "vcmpDisconnectReasonQuit";
	case vcmpDisconnectReasonKick:
		return "vcmpDisconnectReasonKick";
	case vcmpDisconnectReasonCrash:
		return "vcmpDisconnectReasonCrash";
	case vcmpDisconnectReasonAntiCheat:
		return "vcmpDisconnectReasonAntiCheat";
	default:
		return "unknown";
	}
}

const char* vcmpBodyPartToString(vcmpBodyPart x)
{
	switch (x)
	{
	case vcmpBodyPartBody:
		return "vcmpBodyPartBody";
	case vcmpBodyPartTorso:
		return "vcmpBodyPartTorso";
	case vcmpBodyPartLeftArm:
		return "vcmpBodyPartLeftArm";
	case vcmpBodyPartRightArm:
		return "vcmpBodyPartRightArm";
	case vcmpBodyPartLeftLeg:
		return "vcmpBodyPartLeftLeg";
	case vcmpBodyPartRightLeg:
		return "vcmpBodyPartRightLeg";
	case vcmpBodyPartHead:
		return "vcmpBodyPartHead";
	case vcmpBodyPartInVehicle:
		return "vcmpBodyPartInVehicle";
	default:
		return "unknown";
	}
}

const char* GetWeatherName(int32_t weatherId)
{
	switch (weatherId)
	{
	case WEATHER_SUNNY:
		return "Sunny";
	case WEATHER_CLOUDY:
		return "Cloudy";
	case WEATHER_THUNDERSTORM:
		return "Thunderstorm";
	case WEATHER_FOGGY:
		return "Foggy";
	case WEATHER_EXTRASUNNY:
		return "Extra Sunny";
	case WEATHER_RAINY:
		return "Rainy";
	default:
		return "Unknown";
	}
}
