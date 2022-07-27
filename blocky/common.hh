#pragma once

#include <cstdint>
#include <iostream>


namespace blky {

struct uvec2 final { uint32_t x, y; };


/* ---- global state accessors ---- */
std::istream& GetStream();


/* ---- command handlers ---- */
void Cmd_Embed();
void Cmd_Extract();

}  // namespace blky
