// SPDX-License-Identifier: MIT

#include "converter.h"

#include "ntdlib/sequence_export/ntr/game_profiles.h"

namespace nitrosf2
{

ntdlib::sequence_export::ntr::ArchiveConverter MakeConverter()
{
    ntdlib::sequence_export::ntr::ArchiveConverter converter;
    converter.program = "nitrosf2";
    converter.version_line = "nitrosf2 " NITROSF2_VERSION;
    converter.description = {
        "nitrosf2 converts the music of Nintendo DS games to MIDI, SoundFont 2 and SFZ. Give it a "
        "DS or DSi cartridge image (.nds) or a sound archive (.sdat)."};
    ntdlib::sequence_export::ntr::UseGameProfiles(converter);

    return converter;
}

} // namespace nitrosf2
