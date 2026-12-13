// SPDX-License-Identifier: MIT

// nitrosf2's converter on ntdlib's DS frame (ntdlib/sequence_export/ntr/archive_input.h): its name, its version line,
// its description and the games' profiles (ntdlib/sequence_export/ntr/game_profiles.h), which give what each game's
// code sets before a sequence starts.

#pragma once

#include "ntdlib/sequence_export/ntr/archive_input.h"

namespace nitrosf2
{

// The converter that nitrosf2 runs.
ntdlib::sequence_export::ntr::ArchiveConverter MakeConverter();

} // namespace nitrosf2
