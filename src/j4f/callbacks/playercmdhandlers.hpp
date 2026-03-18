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

#pragma once

#include "../playercmd.hpp"

bool PlayerCmd_Cmds(Player*, const PlayerCmdData*);
bool PlayerCmd_Credits(Player*, const PlayerCmdData*);
bool PlayerCmd_Me(Player*, const PlayerCmdData*);
bool PlayerCmd_Pos(Player*, const PlayerCmdData*);
bool PlayerCmd_Spree(Player*, const PlayerCmdData*);
bool PlayerCmd_Heal(Player*, const PlayerCmdData*);
bool PlayerCmd_Fix(Player*, const PlayerCmdData*);
bool PlayerCmd_Disarm(Player*, const PlayerCmdData*);
bool PlayerCmd_Eject(Player*, const PlayerCmdData*);
bool PlayerCmd_Wep(Player*, const PlayerCmdData*);
bool PlayerCmd_SpawnWep(Player*, const PlayerCmdData*);
