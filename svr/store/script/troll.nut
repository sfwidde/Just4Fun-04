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

// TODO: Improve (optimize) this - cba for now

trollSprites <- array(MAX_PLAYERS);

function ProcessTrollSprites()
{
	local p, name;
	local size, pos, wpts, dist, alpha;
	foreach (i, sprite in trollSprites)
	{
		p = World.FindPlayer(i);
		if (!p || (p == localPlayer.instance))
		{
			trollSprites[i] = null;
			continue;
		}

		name = p.Name.tolower();
		if ((name.find("hanney") == null) &&
			(name.find("yennah") == null) &&
			(name.find("phoenix") == null))
		{
			trollSprites[i] = null;
			continue;
		}

		if (!sprite)
		{
			sprite = GUISprite();
			sprite.SetTexture("hanney.jpg"); // Will be funny until the idiot finds out because he hosts the fucking server
			sprite.Color = Colour(255, 255, 255, 0);
			trollSprites[i] = sprite;
		}

		pos = p.Position + Vector(0.0, 0.0, 2.0);
		dist = localPlayer.position.Distance(pos);
		alpha = (500 - (dist * 50.0).tointeger());
		if (alpha < 1)
		{
			sprite.Alpha = 0;
			continue;
		}
		if (alpha > 255) { alpha = 255; }

		size = (GUI.RelativeFontSize(0.1) / dist).tointeger();
		wpts = GUI.WorldPosToScreen(pos);
		sprite.Size = VectorScreen(size, size);
		sprite.Position = VectorScreen(wpts.X, wpts.Y);
		sprite.Alpha = (wpts.Z < 1.0) ? alpha : 0;
	}
}
