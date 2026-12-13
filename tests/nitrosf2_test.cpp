// SPDX-License-Identifier: MIT

// Without an argument, tests nitrosf2's converter (converter.h): its name and version, its help, and the games'
// profiles. With a sound archive or a cartridge image, converts it as nitrosf2 does into a temporary folder, and fails
// where the conversion of a sequence fails. The unit tests of the code in ntdlib and seqlib are in those libraries.
//
//     nitrosf2_test [<archive.sdat | image.nds>]

#include <string>
#include <vector>

#include "ntdlib/sequence_export/ntr/archive_input.h"
#include "xsflib/testing/check.h"
#include "xsflib/testing/temp_folder.h"

#include "converter.h"

namespace
{

// The program's name and version line.
void TestNames()
{
    const ntdlib::sequence_export::ntr::ArchiveConverter converter = nitrosf2::MakeConverter();

    XSFLIB_CHECK(converter.program == "nitrosf2");
    XSFLIB_CHECK(converter.version_line == "nitrosf2 " NITROSF2_VERSION);
}

// The help starts with the usage line, then the description.
void TestHelp()
{
    const ntdlib::sequence_export::ntr::ArchiveConverter converter = nitrosf2::MakeConverter();

    const std::string help = ntdlib::sequence_export::ntr::UsageText(converter);

    XSFLIB_CHECK(help.starts_with("usage: nitrosf2 "));
    XSFLIB_CHECK(help.find("nitrosf2 converts the music of Nintendo DS games") != std::string::npos);
    XSFLIB_CHECK(help.find("--fix-driver-bugs") != std::string::npos);
}

// The converter plays each sequence as the game's profile starts it.
void TestProfiles()
{
    const ntdlib::sequence_export::ntr::ArchiveConverter converter = nitrosf2::MakeConverter();

    XSFLIB_CHECK(static_cast<bool>(converter.game_settings));
    XSFLIB_CHECK(static_cast<bool>(converter.arrangements));
}

// Converts `input` as nitrosf2 does, quietly, into a temporary folder. Returns the program's exit status.
int ConvertInput(const std::string& input)
{
    const ntdlib::sequence_export::ntr::ArchiveConverter converter = nitrosf2::MakeConverter();
    const xsflib::testing::TempFolder folder("nitrosf2_test");
    std::string program = "nitrosf2";
    std::string quiet = "-q";
    std::string output = "-o";
    std::string path = folder.Path().string();
    std::string archive = input;
    std::vector<char*> arguments = {program.data(), quiet.data(), output.data(), path.data(), archive.data()};

    return ntdlib::sequence_export::ntr::RunArchiveConverter(static_cast<int>(arguments.size()), arguments.data(),
                                                             converter);
}

} // namespace

int main(int argc, char** argv)
{
    if (argc == 2)
    {
        return ConvertInput(argv[1]);
    }

    const auto tests = []
    {
        TestNames();
        TestHelp();
        TestProfiles();
    };

    return xsflib::testing::RunTest("nitrosf2", tests);
}
