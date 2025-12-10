project('sdl3_mixer', 'c',
  version: '207b0')

sdl_dep = dependency('sdl3', version: '>=3.3.3')

# Built-in decoders
if get_option('enable_aiff')
  feature_args += '-DDECODER_AIFF'
endif

if get_option('enable_wav')
  feature_args += '-DDECODER_WAV'
endif

if get_option('enable_voc')
  feature_args += '-DDECODER_VOC'
endif

if get_option('enable_au')
  feature_args += '-DDECODER_AU'
endif

# Decoders needing libraries
flac_dep = dependency('flac', required: get_option('enable_flac_libflac'))
if flac_dep.found()
  feature_args += '-DDECODER_FLAC_LIBFLAC'
endif

if get_option('enable_flac_drflac')
  feature_args += '-DDECODER_FLAC_DRFLAC'
endif

libgme_dep = dependency('libgme', required: get_option('enable_gme'))
if libgme_dep.found()
  feature_args += '-DDECODER_GME'
endif

libxmp = dependency('libxmp', required: get_option('enable_xmp'))
if libxmp_dep.found()
  feature_args += '-DDECODER_XMP'
endif

mpg123_dep = dependency('mpg123', required: get_option('enable_mp3_mpg123'))
if flac_dep.found()
  feature_args += '-DDECODER_MPG_MPG123'
endif

if get_option('enable_mp3_drmp3')
  feature_args += '-DDECODER_MP3_DRMP3'
endif

fluidsynth_dep = dependency('fluidsynth', required: get_option('enable_midi_fluidsynth'))
if fluidsynth_dep.found()
  feature_args += '-DDECODER_MIDI_FLUIDSYNTH'
endif

if get_option('enable_midi_timidity')
  feature_args += '-DDECODER_MIDI_TIMIDITY'
endif

opus_dep = dependency('opus', required: get_option('enable_opus'))
if opus_dep.found()
  feature_args += '-DDECODER_OPUS'
endif

if get_option('enable_vorbis_stb')
  feature_args += '-DDECODER_OGGVORBIS_STB'
endif

libvorbisfile_dep = dependency('vorbisfile', required: get_option('enable_vorbis_libvorbisfile'))
if opus_dep.found()
  feature_args += '-DDECODER_OGGVORBIS_LIBVORBISFILE'
endif

libvorbisfile_dep = dependency('vorbisfile', required: get_option('enable_vorbis_libvorbisfile'))
if opus_dep.found()
  feature_args += '-DDECODER_OGGVORBIS_LIBVORBISFILE'
endif

wavpack_dep = dependency('wavpack', required: get_option('enable_wavpack'))
if wavpack_dep.found()
  feature_args += '-DDECODER_WAVPACK'
endif

ogg_dep = dependency(
  'ogg',
  required: (
    get_option('enable_vorbis_vorbisfile') or
    get_option('enable_flac_libflac') or
    get_option('enable_opus')
  )
)

mixer_src = files(
  'src/SDL_mixer.c',
  'src/SDL_mixer_metadata_tags.c',
  'src/SDL_mixer_spatialization.c',
  'src/decoder_aiff.c',
  'src/decoder_au.c',
  'src/decoder_drflac.c',
  'src/decoder_drmp3.c',
  'src/decoder_flac.c',
  'src/decoder_fluidsynth.c',
  'src/decoder_gme.c',
  'src/decoder_mpg123.c',
  'src/decoder_opus.c',
  'src/decoder_raw.c',
  'src/decoder_sinewave.c',
  'src/decoder_stb_vorbis.c',
  'src/decoder_timidity.c',
  'src/decoder_voc.c',
  'src/decoder_vorbis.c',
  'src/decoder_wav.c',
  'src/decoder_wavpack.c',
  'src/decoder_xmp.c',
  'src/timidity/common.c',
  'src/timidity/instrum.c',
  'src/timidity/mix.c',
  'src/timidity/output.c',
  'src/timidity/playmidi.c',
  'src/timidity/readmidi.c',
  'src/timidity/resample.c',
  'src/timidity/tables.c',
  'src/timidity/timidity.c',
)

mixer_lib = library('sdl3_mixer',
  mixer_src,
  c_args: feature_args,
  include_directories: 'include',
  dependencies: [sdl_dep])

sdl3_mixer_dep = declare_dependency(include_directories: 'include',
  link_with: mixer_lib)
