# nitrosf2

nitrosf2 converts the music of Nintendo DS games to MIDI, SoundFont 2 and SFZ. Each sequence gets a MIDI file and a
SoundFont containing its instruments. SFZ output is written beside them.

Drop cartridge images or sound archives onto `nitrosf2.exe` on Windows or `Nitrosf2.app` on macOS. Output goes in a
folder beside each one. From a terminal:

```
usage: nitrosf2 [options] <input> [<input> ...]

nitrosf2 converts the music of Nintendo DS games to MIDI, SoundFont 2 and SFZ.
Give it a DS or DSi cartridge image (.nds) or a sound archive (.sdat).

A cartridge image gives each sound archive in its files a folder of its own in
the image's output folder, and so does each folder of DSE's songs (.smd) and
sound effects (.sed). A sound effect is named after its file and its slot:
se_sys_005. The songs of Universomo's driver (.ums, as in Beat City) go in the
folder universomo, each named after its file: au81. The sounds of Nintendo SPD's
driver (sounddata.bin, as in Super Princess Peach) go in the folder spd, each
named after its block and its sound: 01_000. The music files of Krawall on the
DS (.mus, as in M&M's Break 'Em) go in the folder krawall, each named after its
file: 1_Menu. The music of Amaze Entertainment's module player
(Sound/SoundData.rom, as in LEGO Star Wars II) goes in the folder amaze, a piece
for each state in which the game starts a music number, named after the number
and the state: 10_SECTION1. Neither gets SFZ files.

Each sequence gets <name>.mid, <name>.sf2 and an SFZ file for each track in
sfz/<name>. Shared samples go in sfz/samples. The files go in a folder next to
the input, named after it with "_nitrosf2" added. You can also drop files on
nitrosf2.exe on Windows or Nitrosf2.app on macOS.

options:
  -o, --output DIR   put the files in DIR (one input only)
  --only REGEX       convert only the sequences whose name matches (for example
                     --only BGM)
  --loops N          repeat the main loop N times (default 1); MIDI loop markers
                     are included for players that support them
  --fix-driver-bugs  fix the known bugs of the game's sound driver (default:
                     convert them as the game plays them)
  --seed N           the driver's initial random state (default 0x12345678)
  --var N=V          set variable N (0-15 player, 16-31 global) to V before each
                     sequence starts; repeat for more variables
  --dse-model earlier|later
                     convert DSE songs and sound effects on the model of
                     Explorers of Time (earlier) or Explorers of Sky (later)
                     where no model covers the game's driver build; the result
                     only approximates the game. Packs compressed other than
                     with LZ77 or in GFSA archives aren't found, and give no
                     warning.
  --list             list the sequences, then stop
  -q, --quiet        print errors and warnings only
  --version          show the version
  -h, --help         show this help
```

nitrosf2 exits with 0 when every input converts, 1 when one fails, and 2 for a bad command line, such as an
unknown option or a value out of range. The report goes to standard output, and errors, warnings and notes go to
standard error.

nitrosf2 reads DS and DSi cartridge images (`.nds`) and loose sound archives (`.sdat`). The default output folder is
`<input name>_nitrosf2`, beside the input.

An image can contain more than one sound archive, and an archive can sit in any file of the image's file system,
whatever the file is called. Each archive gets a folder of its own in the image's output folder. So does each folder of
songs and sound effects of Procyon Studio's driver, and each folder of Universomo's songs (see below). The image's ARM7
program gives the build of the DS's sound driver that plays the archive. A loose archive plays on the most common
build.

Each sequence gets these files:

- `<name>.mid`: the sequence as a standard MIDI file.
- `<name>.sf2`: a SoundFont that contains the sequence's instruments.
- `sfz/<name>/`: an SFZ file for each MIDI track.
- `sfz/samples/`: the WAV samples that all of the folder's SFZ files share.

A piece in the folders `krawall` and `amaze` gets only the MIDI file and the SoundFont.

## Supported games

Nearly every DS game plays its music through the sound archives (SDAT) and the sound driver of Nintendo's SDK.
nitrosf2 converts every sequence of such an archive, the sequences of its sequence archives included.

Osu! Tatakae! Ouendan plays the music of its tutorial as 8 sequences, `SEQ_TUTORIAL_INTRO` to `SEQ_TUTORIAL_SONG`.
The game plays each one as its archive defines it, and nitrosf2 converts them. The rest of its music is streamed
recordings, and so is all the music of Moero! Nekketsu Rhythm Damashii: Osu! Tatakae! Ouendan 2 and Elite Beat Agents.
nitrosf2 doesn't convert streamed recordings. The other sequences of the three games are sound effects.

nitrosf2 also converts the songs and sound effects of Digital Sound Elements (DSE), Procyon Studio's sound driver.
These games use builds of it that nitrosf2 models:

- Pokémon Mystery Dungeon: Explorers of Time, Explorers of Darkness and Explorers of Sky
- Professor Layton and the Diabolical Box, Professor Layton and the Unwound Future, and Professor Layton and the Last
  Specter, with its London Life
- Soma Bringer (Japan)
- Luminous Arc and Luminous Arc 2
- Luminous Arc 3: Eyes (Japan)
- Inazuma Eleven, Inazuma Eleven 2: Kyoui no Shinryakusha Fire, and Inazuma Eleven 3: Sekai e no Chousen!! Bomber
  and The Ogre (Japan)
- Fushigi no Dungeon: Fuurai no Shiren DS 2: Sabaku no Majou, Fuurai no Shiren 4: Kami no Hitomi to Akuma no Heso,
  and Fuurai no Shiren 5: Fortune Tower to Unmei no Dice (Japan)
- Ni no Kuni: Shikkoku no Madoushi (Japan)
- Nine Hours, Nine Persons, Nine Doors (USA)

DSE's driver steps its songs on a timer that the game sets. Most games set 10 ms. The main game of Professor Layton
and the Last Specter steps once a video frame, every 16.715 ms, and its London Life every 10 ms. Nine Hours, Nine
Persons, Nine Doors steps once a video frame too. nitrosf2 plays each song at its game's rate.

DSE's driver also drops the fraction of each channel's timer period, so its high notes play sharp of their keys. A
sequence's SoundFont tunes each key that the sequence plays to the driver's pitch, and the SFZ files and the banks tune
every key. A bent note that sounds alone on its MIDI channel gets the pitch bend at which the driver plays it. A note
that the channel's bend would play more than 5 cents off moves to a channel of its own while one is free. Notes that
share a channel under one bend can still play a few cents off.

Ni no Kuni contains six sequenced pieces that the game never plays: no code in it loads a song. Its music is streamed
recordings, which nitrosf2 doesn't convert. The six pieces convert on the driver of Inazuma Eleven 3, whose code the
game shares, and on the 10 voices that the game leaves to it. The game's stream player keeps the other six voices from
its start-up on.

Nine Hours, Nine Persons, Nine Doors contains 18 sequenced songs, and nitrosf2 converts all of them on DSE's voices 0
to 13, the voices that the game gives the driver. The game plays 17 of them as sequences. The rest of its music is 8
streamed recordings, which nitrosf2 doesn't convert. The game plays `M17_BGM_E_11` only as one of those recordings.

A sound effect is named after its file and its slot, such as `se_sys_005`. Apart from the Explorers games, most of
these games keep their sound effects in a layout of bank that nitrosf2 doesn't read yet. nitrosf2 then converts their
songs only, and gives a warning for each such bank.

Where two DSE banks of one folder share an id, the SFZ files name their samples after the banks' files. The samples of
the two banks then stay apart in `sfz/samples/`.

Other games use other builds of DSE's driver, and nitrosf2 has no model of those yet. It finds their songs and sound
effects, in the file system or inside the games' packs, but converts them only when you ask for it with `--dse-model`.
They then play on the model of one of the Explorers games, and the result only approximates what the game plays. Without
the option, `--list` doesn't show them, and a warning gives their count. nitrosf2 doesn't find songs in packs
compressed other than with the SDK's LZ77 or in Level-5's GFSA archives. Such an image gives no warning about them.

nitrosf2 converts the songs of Universomo's tracker driver too. Beat City uses it. Its 147 songs go in the folder
`universomo`, each named after its song file, such as `au12`. Songs 81 to 146 are the music, and the rest are sound
effects. The game's table of sounds says which songs loop.

Super Princess Peach plays its sounds on Nintendo SPD's driver, and nitrosf2 converts them too. They go in the folder
`spd`, each named after its block and its index in the block, such as `01_000`. Block 0 contains the sounds that every
scene of the game loads, and each other block contains one scene's sounds. Some sound effects of block 0 play the
instruments of whichever scene is loaded. nitrosf2 can't convert those alone yet. It lists each one as not converted
and goes on with the rest.

A few sounds get no file. Eight of them only start another sound, which then plays in their place, and the report
names each as an alias of that sound. The game's code can also set a flag that sends two pieces, 02_007 and 03_002, on
to sections that they don't reach otherwise. Those pieces convert twice: as they start, and with the flag set
(`02_007_FLAG1`, `03_002_FLAG1`). Their six sections get no file of their own, and the report names each.

M&M's Break 'Em plays its music on a DS build of Krawall, a module player, and nitrosf2 converts its 23 pieces. They
go in the folder `krawall`, each named after its music file, such as `1_Menu`. Both revisions of the USA release give
the same files. The game plays its sound effects as samples, with no sequence, and nitrosf2 has nothing of them to
convert.

LEGO Star Wars II: The Original Trilogy plays its music on Amaze Entertainment's module player, and nitrosf2 converts
its 29 music numbers. They go in the folder `amaze`, each named after its number, such as `10`. Where the game starts
a number at one of its later sections, that start gets files of its own, such as `10_SECTION1`: 38 pieces in all. The
USA (both revisions), European and Japanese releases give the same music. The game plays its sound effects as
samples, with no sequence, and nitrosf2 has nothing of them to convert.

A game that plays its music through another driver, or only as streamed recordings, has nothing that nitrosf2 can
convert yet. nitrosf2 then says that it found no sequences.

### Games' profiles

A game's code often changes what a sequence plays. It sets a variable that the sequence reads, gives some tracks other
channels, starts the console's reverb or sets a track's volume. nitrosf2 contains a profile of what the code of these
games does there:

| Game | Version | What the profile sets |
|---|---|---|
| New Super Mario Bros. | Every region | The red coins' rising notes, one track for each coin |
| New Super Mario Bros. | USA | The faster music once a level's time runs low or a player leads in Mario vs. Luigi, and the World 8 map with every track |
| Mario Kart DS | USA | A program for each driver, the pans of four sound effects, and each course's music on the final lap: faster and a semitone up |
| Pokémon Diamond and Pearl | Every region | The reverb and the channels of the title and the ending, and the TV's music at the volume that the player's room sets |
| Pokémon Platinum | Every region | The reverb and the channels of the title and the ending, the TV's music at the volume that the player's room sets, and the faster end of a round in the Wi-Fi Plaza's game |
| Pokémon HeartGold and SoulSilver | Every region | The channels of the title and the ending, and the faster end of a round in the Wi-Fi Plaza's game |
| Pokémon Mystery Dungeon: Blue Rescue Team | USA | The reverb, and the channels of the songs' tracks |
| Pokémon Black, White, Black 2 and White 2 | USA | The tracks that play in each area of the field, and the last 20 seconds of a round of Poké Transfer's minigame |
| Pokémon Mystery Dungeon: Explorers of Time, Explorers of Darkness and Explorers of Sky | USA | The level at which the game starts a piece |
| Luminous Arc | USA | The level at which the game starts its music |
| Fushigi no Dungeon: Fuurai no Shiren DS 2 | Japan | The level at which the game starts a song |
| Fuurai no Shiren 4 and Fuurai no Shiren 5 | Japan | The level at which the game starts a song, read from the game's code. In Shiren 5, also the change of level that some scenes make as a song starts |
| Inazuma Eleven, Inazuma Eleven 2: Kyoui no Shinryakusha Fire, and Inazuma Eleven 3: Sekai e no Chousen!! Bomber and The Ogre | Japan (Inazuma Eleven and Inazuma Eleven 2 in revision 1) | The level at which the game starts its songs, read from the game's code |
| Nine Hours, Nine Persons, Nine Doors | USA | The level at which the game's scripts start each song |
| Kingdom Hearts 358/2 Days | USA | The level at which the game starts Entrymulti |
| LEGO Star Wars II: The Original Trilogy | Every region | The level at which the game starts each music number, and the later sections at which it starts some of them |
| The Legend of Zelda: Spirit Tracks | USA and Europe | The mix of each scene: the train's speeds, a chase's distance, a height in one scene, the phases of other scenes, the intros of three pieces |
| The Legend of Zelda: Phantom Hourglass | USA | The sea music of a ship at rest, and the fog with and without the Ghost Ship |

Where a game plays a sequence in more than one way, each way gets files of its own. Their names add a suffix for the way
to the sequence's name, such as `SEQ_18_SLOW` or `BGM_WORLD8_FULL`. A sequence of a game without a profile plays as its
archive gives it.

Some games start a song below full level, and the conversion then plays it at the level of most of the scenes that
start it. A song that several scenes start at another level also converts at each such level, into files named for
that level out of 256, such as `bgm0086_LEVEL256`. The Sky Jukebox of Explorers of Sky plays every piece at full level.

## Drag and drop

- **Windows:** drop one or more inputs onto `nitrosf2.exe`. The console shows the results and waits for Enter before
  closing.
- **macOS:** drop inputs onto `Nitrosf2.app`, or open it to choose files. The app shows the results and can open the
  output folders. The app wraps the command-line program because Finder cannot drop files onto a bare executable. The
  [build](#building) includes the app.

## The conversion

A sequence on the DS is a program as much as a list of notes. nitrosf2 plays each sequence on a model of the DS's
sound driver, frame by frame, and records what the driver plays. The driver has 16 channels. When a sequence asks for
more, the driver drops notes or takes a channel from a note that's playing. The model does the same, so the files drop
the notes that the console drops.

The instruments play the console's PCM8, PCM16 and IMA-ADPCM waves at the rates that the driver sets, and the sound
unit's square waves and noise. The driver drops the fraction of each channel's timer period, so a high note plays sharp
of its key, by a few cents in most music and by more near the top of the range. A sequence's SoundFont tunes each key
that the sequence plays to match. The SFZ files tune every key. A note that bends on a part of its own bends to the
pitch that the channel's timer gives. A preset contains a program's envelope and the track's LFO. Velocity, CC7 and CC11
act squared in SoundFont and SFZ, and the performer writes values that give the driver's level through that law. CC11
also contains the volumes that the archive and the game give a sequence and its tracks. CC1 sets the LFO's depth.

The DS pans linearly, and a sound panned to one side loses level at the centre. CC10 sets each pan's position for the
sin/cos law of MIDI RP-036, and CC11 and the zones set the level that the DS's pan gives. Where the track's LFO moves
the pan of a note that plays alone on its part, with no other note in its release, CC10 and CC11 follow the pan
frame by frame, and CC1 stays at 0.

The driver adds an instrument's pan to the track's pan, and DSE's driver adds a split's pan to the channel's pan.
CC10 and CC11 follow the track's pan. A program with an instrument or a split off the centre gets a preset for each
pan that its track has when a note starts, and the preset's zones contain the rest of the sum. A zone's pan can then
pass the SoundFont pan generator's range of -500 to 500. The generator contains the pan up to that range, and a
modulator without a source contains the rest. The SFZ files write such a pan as it is, beyond `pan`'s range of -100
to 100. Where the track's pan changes during such a note, the note keeps the pan of its start, and the report counts
it as an approximation.

A sequence that loops plays its main loop once by default, with loop markers for players that loop on them. A sound
that holds a note for ever ends 10 s after it settles.

A sequence that the game's sound archive gives a volume of 0 converts silent, because the game plays it silent too.
The report says so for each such sequence.

DSE's driver has a known bug, and by default nitrosf2 plays it as the game does. When a key group of the bank has no
voice left, and no voice of the group ranks below the new note (by its priority and the stage of its envelope), as when
every voice of the group started in the same tick, the driver takes the last voice of the group's range, whatever plays
there. The note on that voice stops at once. In Explorers of Sky, programs 69, 72, 73 and 76 play two samples on keys 79
and 80 in a group of one voice, and songs such as `bgm0156` (Sky Peak Prairie) lose notes this way, one of them at
33.8 s. In Nine Hours, Nine Persons, Nine Doors, only `M12_BGM_D_05` reaches the bug, and the notes that it cuts are in
their release. With `--fix-driver-bugs`, such a note gets a free voice, or a voice that ranks below it, as any other
note does. The files then depart from the game. The voices that later notes get can change too, so a few notes
elsewhere in a song can start or end otherwise, and a song can loop at another place. No other driver that nitrosf2
converts has a known bug, and the option changes only DSE songs.

### Universomo's songs

Universomo's driver is a tracker: each track of a song plays on one of the sound unit's channels, a row at a time, and
the game runs it once a frame (59.83 times a second). nitrosf2 plays each song on a model of the driver, tick by tick,
and records the sound unit's commands. Each track becomes a MIDI track. A note starts where the driver sets up its
channel and ends at the track's next note, or where a sample that plays once ends. The driver's slides, tone
portamento, vibrato and arpeggios become pitch bends, and its volume slides CC11. The level is linear in the channel's
volume, in the steps that the sound unit plays, and CC11 sets it through the squared law. Each sample of the bank
that a song plays is a preset over every key, with its loop. Even channels pan to 74 of 127 and odd ones to 54, as the
driver sets them.

The game's code plays every song at the same volume and changes nothing in a song from one stage to another. A song
that loops goes back to its start. The vibrato's phase carries over from one pass to the next, so in a few songs
each pass bends a little differently. The loop markers then repeat one pass, and the report counts the approximation.

### Nintendo SPD's sounds

The driver runs on the DS's second processor once a frame, about 128 times a second. nitrosf2 plays each sound on a
model of the whole driver, frame by frame, and records what the driver writes to the sound unit: each of the unit's 16
channels becomes a MIDI track, and each start of a channel a note. A MIDI tick is one of the driver's frames. The
channel's timer becomes the key and a pitch bend, so the driver's envelopes, vibrato, sweeps and fades come out as CC11
and pitch bends at the levels and pitches that the game plays. Each sample is a preset over every key, with its loop.

A sound can start other sounds as it starts or ends, and they play in the same file. A sound that loops plays from
the start of its longest loop, and the loop markers repeat that loop. Where the driver moves a note by a frame from
one pass to the next, the markers repeat one pass, and the report counts the approximation.

### Krawall's music

Krawall mixes the music in software on the ARM9. The sound stream of Nintendo's SDK plays the mix on two channels at
about 16,364 samples a second. Each piece is a module in a music file (`.mus`), and each sample is a file of its own
(`.sfx`). nitrosf2 plays each piece on a model of the player and its mixer, tick by tick, with the samples where the
game's loader places them. A tick falls on a sample of the mix, not on a video frame. The levels and the pans follow
the mixer: each side's volume comes from the channel's volume, the master volumes and the channel's linear pan. The
times and the pitches follow the rate of the mix.

The mixer interpolates linearly between a sample's points, and a SoundFont player interpolates in another way. The
report counts each note's interpolation as an approximation.

### Amaze Entertainment's module player

LEGO Star Wars II's music runs on a module player on the ARM9, which sends its notes to the sound unit's channels once
a tick. nitrosf2 runs the game's code on a model of the DS for each piece and records what the player sends to the
channels in each tick, so nothing about the player is modelled. Each of the sound unit's 16 channels becomes a MIDI
track. A note starts where a channel is set up and started, and ends where it stops, where the next note takes the
channel, or where a sample that plays once ends. The channel's timer gives the pitch, and its volume, divider and pan
give the levels of its two sides, with the console's linear pan. Each sample is a preset over every key, with its loop.

A MIDI tick is a tick of the player at the module's tempo. The game runs the player on video frames, so a tick whose
time falls between two frames plays on the next frame in the game, up to 16.7 ms later. The report counts those
notes. The game starts most numbers at full level and some at the level of its music option (95 of 128). The files
play each piece at the level of most of the scenes that start it. With more than 15 channels playing notes, some
channels share a MIDI channel, and the report warns where their notes overlap.

### Players

The MIDI, SoundFont and SFZ files are written for a player that follows the standards in full: the Complete MIDI 1.0
Detailed Specification with Standard MIDI Files 1.0, General MIDI 2, the SoundFont 2.04 specification and the SFZ
opcode documentation at sfzformat.com. Such a player departs from them only where every SoundFont player found does,
in three ways:

- **Attenuation.** SoundFont players apply 0.4 of a zone's initialAttenuation. The files take that into account: the
  generator contains 2.5 times the attenuation that the specification calls for, up to the generator's limit of
  1440 cB. Those players play that limit as 57.6 dB, and a modulator without a source contains any attenuation beyond
  it. A player that follows the specification plays such zones too quiet.
- **Pans.** The specification gives the default CC10 modulator an amount of 1000. Every player found plays 500. Each
  global zone therefore contains a CC10 modulator of amount 500 in place of the default one.
- **Resonance.** SoundFont players play a filter resonance of r dB as r - 3 dB at the cutoff. The DS has no filter,
  and the files set none, so this exception doesn't reach them.

On the DS, a sound panned fully to one side plays 3 dB louder than at the centre, and a SoundFont zone can't play above
its sample's level. Every SoundFont therefore plays 3 dB under the game, whatever its zones' pans. The files of a game
keep the balance that the game gives them. The SFZ files play at the game's level.

A preset that MIDI channel 10 plays also has a copy in bank 128, where players look for drums.

The SoundFont players tested are FluidSynth 2.6.3 and BASSMIDI 2.4.16. They depart from the standards in other ways
too:

- **Level.** FluidSynth runs the SoundFont low-pass filter on every note, including notes whose filter is open. The
  filter divides the level by the square root of its Q, and FluidSynth converts the default resonance of 0 dB to a Q
  of 0.707. Every note therefore plays 1.5 dB louder than the SoundFont specifies. Multiplying FluidSynth's gain by
  0.84 gives the specified level.
- **Envelopes.** The times follow the 100 dB range of the specification. FluidSynth uses 96 dB. Decays and releases
  then fall 4% slower in decibels, and sustain levels are 4% shallower: -11.9 dB plays as -11.4 dB. FluidSynth also
  slows any release faster than 15.6 ms (-7200 timecents) to that time.
- **Pitch.** FluidSynth rounds pitch down to whole cents. A note that the files bend by a fraction of a cent, as they
  do to follow the DS's timers, can play almost a cent flat.
- **Note timing.** FluidSynth applies MIDI events at the start of each block of 64 samples. Notes can start up to 64
  samples late, about 1.5 ms at 44.1 kHz. FluidSynth also holds every note for at least 10 ms
  (`synth.min-note-length`), so shorter notes sound longer than in the game.
- **LFOs.** In the SDK's sequences, CC1 sets the depth of the LFO through a modulator in each preset. BASSMIDI 2.4.16
  ignores those modulators. CC1 then applies the specification's default vibrato in every zone instead, 50 cents at
  CC1 127, whatever the depth of the game's LFO. A volume LFO becomes such a vibrato.
- **Attenuation beyond 57.6 dB.** FluidSynth 2.4.5 and later apply the modulator without a source. BASSMIDI ignores
  it, so a zone that the game plays more than 57.6 dB down plays at 57.6 dB down there.
- **Pans beyond the generator's range.** FluidSynth 2.4.5 and later apply the modulator without a source that contains
  the rest of a zone's pan. BASSMIDI ignores it and plays such a zone at the generator's limit of -500 or 500. The
  note then plays nearer the centre than in the game.
- **Reverb time.** Where a game starts the console's echo, the MIDI file gives the time in which its repeats fall by
  60 dB, in General MIDI 2's Reverb Time message. BASSMIDI 2.4.16 follows the message. FluidSynth 2.6.3 ignores it,
  and its reverb falls 60 dB in 2.37 s.
- **Program changes.** Apple's built-in synth, AUMIDISynth in macOS 27.2.1, resets a channel's volume, pan and
  expression (CC7, CC10 and CC11) when a program change selects another preset. AVMIDIPlayer and the players built on
  it, such as MinimalMIDIPlayer 1.13, use the same synth. MIDI 1.0 keeps the three controllers across a program change.
  A track in the MIDI files sets them at its start and selects its preset directly before its first note. In Apple's
  synth, the track therefore plays centred, at the default volume and expression, until the track sends them again.
  Each later change of preset does the same.

### SFZ

SFZ players ignore MIDI channels, and each file contains one instrument. Load the MIDI file in a DAW and assign an SFZ
player to each track with its matching file. The player tested is sfizz 1.2.3. The DS's channels don't interpolate,
so the regions set `sample_quality=0`.

sfizz 1.2.3 departs from the opcode documentation in these ways:

- **Decays and releases.** sfizz ends them sooner than the documentation's curve. Over the specified time, sfizz
  falls by a factor of e^-9, 78.17 dB, where the documentation falls 69.49 dB. Where the game has fallen 40 dB, sfizz
  has fallen 45 dB.
- **Short decays and releases.** sfizz makes each decay and release last at least 6 ms. The documentation sets no such
  floor. A shorter time plays over 6 ms.
- **Mono samples.** sfizz pans a mono sample by the sin/cos law and then raises both sides by 3 dB. Every sample of
  the files is mono. Every region therefore plays 3 dB above the game's level, at every pan. The balance of the mix
  stays the same. Lowering sfizz's volume by 3 dB gives the game's level.
- **Repeated keys.** A key group in sfizz never cuts a note of the same key as the new note. The documentation's
  `off_by` cuts it. Where a DSE key group strikes a key again on one part, the earlier note keeps playing in sfizz.
- **Streaming.** During offline rendering, streamed samples can fall silent after their preloaded part. The files
  request full loading with `hint_ram_based=1`. sfizz prints "Unsupported value for hint_stealing: 1" for this. The
  message is harmless.

The opcodes follow their documentation at sfzformat.com, with two exceptions:

- **Long decays and holds.** An `ampeg_decay` or an `ampeg_hold` can last longer than the documented limit of 100 s,
  because the game's envelope does. The files keep the game's time.
- **Pans beyond 100.** A region's `pan` can pass the documented range of -100 to 100, so that the region and CC10 add
  up to the pan that the driver plays. The files keep the value. sfizz 1.2.3 adds it to CC10's pan and plays the sum
  within full left and full right.

## Differences from the game

- The driver's envelopes don't have the shapes of SoundFont's. The attack, decay and release take the times that fit
  the driver's curves best.
- The console's reverb is an echo. The sound unit records the mix and plays it back after a fixed delay, quieter each
  time. MIDI and SoundFont 2 can't express an echo. Where a game starts it, CC91 sets its level, and the MIDI file
  gives the player's reverb the time in which the repeats fall by 60 dB. A reverb with that time still sounds
  different from the repeats. The report lists the echo as an approximation.
- General MIDI 2 stores reverb times from 0.37 s to 8.8 s. The echoes of Pokémon Diamond, Pearl and Platinum and of
  Blue Rescue Team fall 60 dB in 0.21 to 0.30 s, and their files give 0.37 s. The report gives the game's time.
- The surround mode of the SDK's output effect is left out. The files play in plain stereo.
- Super Princess Peach's driver makes an echo by recording its output and playing the recording back. MIDI and
  SoundFont can't express that. Each part sends CC91 at the echo's level to the player's reverb instead, and the MIDI
  file gives the time in which the repeats fall by 60 dB at each level. The report counts the notes that play it.
- Super Princess Peach's code changes the pitch and the tempo of its music with Peach's moods. The files play each
  piece as it starts, before any of that.
- The sequences of Nanostray 2, Call of Duty 4: Modern Warfare, Call of Duty: Modern Warfare 3: Defiance and 007: Blood
  Stone use banks whose samples don't fit in the DS's 4 MiB of main memory. nitrosf2 converts them with
  every sample of the bank loaded.
- The LFO is a sine on the DS and a triangle in SoundFont. SoundFont has no pan LFO. On a part that plays one note at
  a time, CC10 follows it. A pan LFO on notes that overlap on one part is only in the SFZ files.
- Fades and other changes that the game's code makes during play stay out, unless a profile lists them.
- A player that loops on the loop markers cuts the notes that sound across a song's loop end. The game lets them
  ring on.
- DSE's driver can play two notes of a key group of one voice at once, as when both start in the same tick. In a
  SoundFont the group is an exclusive class, and in SFZ a `group` with `off_by`: a note of the class ends the others
  on its MIDI channel. The second note therefore plays on another channel. Where no channel is free, it ends the first
  one, and the report lists it as "note that cuts a held note of its key group in SoundFont and SFZ (no MIDI channel
  free)".
- SoundFont players interpolate between a sample's points, and the DS's channels don't. A sample with a lot of high
  frequencies, such as a drum, therefore plays a little quieter and duller in a SoundFont player. Beat City's music
  plays close to the game's level. The SFZ files set `sample_quality=0` and play without interpolation.

## Building

Requires C++20 and CMake 3.20 or later. nitrosf2 supports macOS on Apple Silicon and Windows x64 with clang-cl.

- **Windows:** install Visual Studio 2022 with "Desktop development with C++", including CMake. Add the "C++ Clang tools
  for Windows" component. Use Developer PowerShell or Developer Command Prompt.
- **macOS:** install Xcode command line tools (`xcode-select --install`) and CMake (`brew install cmake` or the
  installer from cmake.org).

nitrosf2 builds on three libraries: seqlib, xsflib and ntdlib. The repository contains them as Git submodules in
`externals/`. Clone it with its submodules:

```sh
git clone --recursive <repository URL>
```

In a clone made without `--recursive`, run `git submodule update --init` first.

From the repository root:

```sh
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build -C Release
```

On Windows, the first command is `cmake -S . -B build -A x64 -T ClangCL`. It selects clang-cl and 64-bit output.
`CMakePresets.json` also has `release` and `debug` presets: `cmake --preset release`, `cmake --build --preset release`
and `ctest --preset release`. `-DNITROSF2_TESTS=OFF` leaves the tests out of a build.

The executable is `build/nitrosf2`, or `build/Release/nitrosf2.exe` with Visual Studio. macOS builds also produce
`build/Nitrosf2.app`. The app contains a copy of the program. You can move the app elsewhere.

C++ formatting uses clang-format with the repository's `.clang-format`.

## Tests

`ctest` checks that the program reports its version and refuses a variable out of range, and runs the unit test of the
program's converter (`tests/nitrosf2_test.cpp`). `-DNITROSF2_TEST_ARCHIVE=path/to/archive.sdat` also converts every
sequence of an archive or an image with that test. The conversion and the games' profiles are in ntdlib. ntdlib's
tests cover them with small archives and profiles built by hand, and they require no game data.

## Credits

The credits for the code that nitrosf2 builds on are in the READMEs of its libraries.

## Licence

nitrosf2 is under the [MIT](LICENSE) licence. The libraries it builds on, seqlib, xsflib and ntdlib, are under the MIT
licence too. One file of ntdlib is the exception: its DEFLATE decoder is adapted from Mark Adler's puff and is under the
zlib licence. `THIRD-PARTY-NOTICES.md` gives their licence texts. Game data is not covered by this licence.
