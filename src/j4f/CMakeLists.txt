# "Just4Fun" Vice City: Multiplayer (VC:MP) 0.4 server
#
# Module: j4f | File: CMakeLists.txt | Created: 2025-09-10
# Author: sfwidde (Kelvin)

add_library(
	j4f

	main.cpp
	logger.cpp
	loader.cpp
	stream.cpp
	timer.cpp
	playercmd.cpp
	entity/entity.cpp
	entity/player.cpp
	entity/vehicle.cpp
	entity/pickup.cpp
	callbacks/timercallbacks.cpp
	callbacks/playercmdhandlers.cpp
)
