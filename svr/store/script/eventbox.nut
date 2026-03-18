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

const MAX_EVENTBOX_LINES       = 10;
const MAX_EVENTBOX_LINE_LENGTH = 40;
const EVENTBOX_LINE_FONT_NAME  = "Consolas";
const EVENTBOX_LINE_LIFESPAN   = 10000; // 10s
const EVENTBOX_LINE_MOVE_TIMES = 4;

class EventboxLine
{
	label       = null;
	active      = false;
	activeTicks = 0;
	moving      = false;
	moveCount   = 0;
}

function EventboxLine::constructor()
{
	label               = ::GUILabel();
	label.Alpha         = 0;
	label.FontName      = EVENTBOX_LINE_FONT_NAME;
	label.FontFlags     = GUI_FFLAG_BOLD | GUI_FFLAG_OUTLINE;
	label.TextAlignment = GUI_ALIGN_RIGHT;
	label.Text          = "";
	Resize();
}

function EventboxLine::Resize()
{
	label.FontSize   = ::GUI.RelativeFontSize(0.0067);
	label.Size       = ::GUI.RelativeVectorScreen(0.328, 0.03);
	label.Position.X = ::GUI.RelativeWidth(0.664);
}

function EventboxLine::IsDone()
{
	return (::Script.GetTicks() - activeTicks) > EVENTBOX_LINE_LIFESPAN;
}

function EventboxLine::Process()
{
	// After lifespan ended, slowly fade out until no longer visible
	if (IsDone() && ((label.Alpha -= 15) <= 0))
	{
		active = false;
		return;
	}

	if (moving)
	{
		// Hasn't been moved enough times as of yet
		if (moveCount < EVENTBOX_LINE_MOVE_TIMES)
		{
			label.Position.Y -= ::GUI.RelativeFontSize(0.0067 / 3.0);
			++moveCount;
		}
		// Stop moving right now
		else
		{
			moving = false;
			moveCount = 0;
		}
	}
}

eventbox <-
{
	linePool = ::array(MAX_EVENTBOX_LINES)
};

function eventbox::Initialize()
{
	// Fill up the line pool
	for (local i = 0; i < MAX_EVENTBOX_LINES; ++i)
	{
		linePool[i] = ::EventboxLine();
	}
}

function eventbox::Process()
{
	foreach (line in linePool)
	{
		if (line.active)
		{
			line.Process();
		}
	}
}

function eventbox::PushBack()
{
	// Keep a reference to the top line so it doesn't get thrown away while we push back
	local topLine = linePool[0];
	for (local i = 0, line; i < (MAX_EVENTBOX_LINES - 1); ++i)
	{
		line = linePool[i] = linePool[i + 1];
		if (line.moving)
		{
			// Move as twice times as intended in the first place
			line.moveCount -= EVENTBOX_LINE_MOVE_TIMES;
		}
		else
		{
			// Lines that are not moving should start doing so
			// to make room for a new message
			line.moving = true;
		}
	}
	// Swap top with bottom
	linePool[MAX_EVENTBOX_LINES - 1] = topLine;
}

function eventbox::AddMessage(message, color = ::Colour(255, 255, 255))
{
	local rem;
	// This message exceeds the length limit for a single line so trim it now
	if (message.len() > MAX_EVENTBOX_LINE_LENGTH)
	{
		local messageEnd = MAX_EVENTBOX_LINE_LENGTH;
		// Contiguous characters that are delimited by spaces are assumed to be words
		// so attempt to cut off wherever the closest space character is at, if any
		for (local i = MAX_EVENTBOX_LINE_LENGTH; i >= 0; --i)
		{
			// Space character found!
			if (message[i] == ' ')
			{
				// Ignore subsequent space characters
				do { --i; } while ((i >= 0) && (message[i] == ' '));

				messageEnd = (i + 1);
				break;
			}
		}

		rem = ::lstrip(message.slice(messageEnd));
		message = message.slice(0, messageEnd);
	}

	// Make room for a new line
	PushBack();

	// Push our message
	local bottomLine = linePool[MAX_EVENTBOX_LINES - 1];
	bottomLine.label.Position.Y = ::GUI.RelativeHeight(0.485);
	bottomLine.label.Text       = message;
	bottomLine.label.TextColor  = color;
	bottomLine.label.Alpha      = 255;
	bottomLine.active           = true;
	bottomLine.activeTicks      = ::Script.GetTicks();
	bottomLine.moving           = false;
	bottomLine.moveCount        = 0;
	// Because message had to be cut off, we have remaining text
	// that has yet to be shown so don't rest until we're entirely done
	if (rem) { AddMessage(rem, color); }
}

function eventbox::HandleServerData(stream)
{
	local r = stream.ReadByte();
	local g = stream.ReadByte();
	local b = stream.ReadByte();
	local message = stream.ReadString();
	AddMessage(message, ::Colour(r, g, b));
}
