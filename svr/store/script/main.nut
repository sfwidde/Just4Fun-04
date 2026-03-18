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

/* Server settings */
const SERVER_NAME = "Just4Fun";
const MAX_PLAYERS = 32;

/* Stream identifiers */
const STREAM_ID_DEATH_COORDS     = -0x131C9B1; // :D
const STREAM_ID_EVENTBOX_MESSAGE = -0x1348BE5;
const STREAM_ID_ON_MOVE          = -0x1352584;
//const STREAM_ID_CHECKPOINT_ENTER = -0x13525D4;

/* Player weapon slots */
const WEAPON_SLOT_UNARMED      = 0;
const WEAPON_SLOT_MELEE        = 1;
const WEAPON_SLOT_THROWABLE    = 2;
const WEAPON_SLOT_HANDGUN      = 3;
const WEAPON_SLOT_SHOTGUN      = 4;
const WEAPON_SLOT_SUBMACHINE   = 5;
const WEAPON_SLOT_ASSAULTRIFLE = 6;
const WEAPON_SLOT_HEAVY        = 7;
const WEAPON_SLOT_SNIPERRIFLE  = 8;

seterrorhandler(function(error)
	{
		// Function where the exception was thrown
		local stackData = getstackinfos(2);
		local stackInfo = "";
		if (stackData)
		{
			// Successfully retrieved stack data, include some additional info for debug
			stackInfo = " (" + stackData.src + ", " + stackData.line + " : " + stackData.func + "())";
		}

		// It's up to the user to report this error to an admin...
		Console.Print("[#FF0000]** pm >> Client script error" + stackInfo + ": " + error + ".");
	});

screenSize <- null;

dofile("utils.nut");
dofile("localplayer.nut");
dofile("eventbox.nut");
dofile("troll.nut");

function Script::ScriptLoad()
{
	::print("\n/*\n * \"" + SERVER_NAME + "\" Vice City: Multiplayer 0.4 server\n * Author: sfwidde (Kelvin)\n * 2025-09-10\n */");
	::srand(::System.GetTimestamp());

	::World.SetStadiumText(SERVER_NAME.toupper() + "          ");
	::screenSize = ::GUI.GetScreenSize();
	::localPlayer.Initialize();
	::eventbox.Initialize();
}

function Script::ScriptProcess()
{
	::localPlayer.OnMove();
	::eventbox.Process();
	::ProcessTrollSprites();
}

function Player::PlayerDeath(player)
{
	// The local player
	if (player.Local) { ::localPlayer.GenerateDeathCoords(); }
}

function Server::ServerData(stream)
{
	local streamId = stream.ReadInt();
	switch (streamId)
	{
	case STREAM_ID_EVENTBOX_MESSAGE:
		::eventbox.HandleServerData(stream);
		return;

	default:
		throw "server provided an unrecognizable stream identifier (" + streamId + ")";
	}
}

function GUI::GameResize(width, height)
{
	::screenSize = ::GUI.GetScreenSize();
}
