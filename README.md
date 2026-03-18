# "Just4Fun" Vice City: Multiplayer (VC:MP) 0.4 Server
This is a port of [**Kelvin**](https://github.com/sfwidde) and
[**Alpays**](https://github.com/Alpays)'s **Just4Fun** VC:MP 0.3z R2 (Squirrel)
server to 0.4 (C++), with slight changes and improvements.

https://github.com/Alpays/03z-funserver

## Compilation
### Requirements
- A C++20 compiler targeting an x86 or x64 CPU.
- CMake 3.13 or newer.

### Tested Compilers
- Microsoft Visual C++ (Windows)
- GNU Compiler Collection (Linux)

1. As long as you are using an overall recent version of either compilers, you
should be fine.
2. In theory, other compilers for these OSes should work, but it is not
guaranteed in any case.
3. Do prefer an x64 architecture over x86 whenever possible.

## Server: Understanding, Running, and Troubleshooting Common Issues
- The server and its resources reside in the `svr` directory found on this
project.
- This is a C++ project—binaries are built as DLL (Windows) and SO (Linux)
modules.
- `j4f` is the main module—the logic of our game mode is implemented there.
- If the server fails to locate required modules for the game mode to load, make
sure of the following:
	1. All required modules (`j4f`, `util`) are present in the root directory.
	If any of these are missing during startup, the server will fail to resolve
	symbols.
	2. A `plugins` folder exists within the root directory. Although this folder
	is unused and shall be left empty, it is required to exist for the server to
	be able to find the `j4f` module. \
	An alternative to this would be to move the `j4f` module into the `plugins`
	folder, then make the server look for `j4f` in `server.cfg` appropriately.
	The downside of this approach is that it would introduce a visual
	inconsistency because the other modules must still reside in the root
	directory for `j4f` to be able to resolve them.

## TO-DO
- Finish porting all commands.
- Add interiors from 0.3z R2.
- Implement Voodoo hydraulics?
- _Consider_ weapon pickups to actually serve a purpose.
- Code review (cleanup/debug/optimize) once the above has been accomplished.