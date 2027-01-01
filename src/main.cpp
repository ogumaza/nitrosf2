// SPDX-License-Identifier: MIT

// nitrosf2: convert the music of Nintendo DS games to MIDI, SoundFont 2 and SFZ.
//
//     nitrosf2 [options] <image.nds | archive.sdat> [...]
//
// Output goes beside each input. Windows accepts files dropped on the executable. macOS uses Nitrosf2.app.
//
// ntdlib's DS frame (ntdlib/sequence_export/ntr/archive_input.h) reads the inputs and the options. A cartridge image
// gives each sound archive (SDAT) that a file of its file system contains, each folder of Procyon Studio's songs and
// sound effects (DSE), each folder of Universomo's songs (.ums), the sounds of Nintendo SPD's driver (sounddata.bin)
// and the music files of Krawall's DS build (.mus). converter.h sets up the converter.

#include "ntdlib/sequence_export/ntr/archive_input.h"

#include "converter.h"

int main(int argc, char** argv)
{
    const ntdlib::sequence_export::ntr::ArchiveConverter converter = nitrosf2::MakeConverter();

    return ntdlib::sequence_export::ntr::RunArchiveConverter(argc, argv, converter, {.status_line = true});
}
