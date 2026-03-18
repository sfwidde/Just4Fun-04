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

function round(x)
{
	return (x >= 0.0) ? floor(x + 0.5) : ceil(x - 0.5);
}

function RandomFloat(min, max)
{
	// https://stackoverflow.com/a/686373/14197165
	return min + (rand() / (RAND_MAX.tofloat() / (max - min)));
}

function GUI::RelativeWidth(x)
{
	return ::round(::screenSize.X * x).tointeger();
}

function GUI::RelativeHeight(x)
{
	return ::round(::screenSize.Y * x).tointeger();
}

function GUI::RelativeVectorScreen(x, y)
{
	return ::VectorScreen(RelativeWidth(x), RelativeHeight(y));
}

function GUI::RelativeFontSize(x)
{
	return ::round((::screenSize.X + ::screenSize.Y) * x).tointeger();
}

// https://bitbucket.org/stormeus/0.4-squirrel/src/3303346a7f41f99bb33e7bd3d840a7155d8bcf86/UtilStructs.cpp#lines-22
function Vector::Distance(other)
{
	return ::sqrt(
		::pow((X - other.X), 2.0) +
		::pow((Y - other.Y), 2.0) +
		::pow((Z - other.Z), 2.0)
	);
}
