#include <sndfile.h>
#include <sndfile.hh>
#include <vector>
#include <algorithm>
#include <string>
#include <iostream>

// this is the best I've got stop judging me
void changeVolume(SF_INFO &sfinfo, SNDFILE* InputFile, SNDFILE* OutputFile, const sf_count_t bufferFrames, std::vector<float> buffer, float SoundDiff) {

    sf_count_t framesRead = 0;
    while ((framesRead = sf_readf_float(InputFile, buffer.data(), bufferFrames)) > 0) {
        sf_count_t totalSamples = framesRead * sfinfo.channels;
        
        for (sf_count_t i = 0; i < totalSamples; ++i) {
            buffer[i] = std::clamp(buffer[i] * SoundDiff, -1.0f, 1.0f);
        }

        sf_writef_float(OutputFile, buffer.data(), framesRead);
    }
}

void changeFileType(SF_INFO sfinfo ,std::string FileFormat, std::vector<float> buffer, SNDFILE* OutputFile) {
    if ((FileFormat == "WAV") || (FileFormat == "wav")) {
        sfinfo.format = SF_FORMAT_WAV | SF_FORMAT_PCM_16;
    }
    if ((FileFormat == "FLAC") || (FileFormat == "flac")) {
        sfinfo.format = SF_FORMAT_FLAC | SF_FORMAT_PCM_16;
    }
    if ((FileFormat == "OGG") || (FileFormat == "ogg")) {
        sfinfo.format = SF_FORMAT_OGG | SF_FORMAT_VORBIS;
    }
    if ((FileFormat == "MP3") || (FileFormat == "mp3")) {
        sfinfo.format = SF_FORMAT_MPEG | SF_FORMAT_MPEG_LAYER_III;
    }
    if ((FileFormat == "AIFF") || (FileFormat == "aiff")) {
        sfinfo.format = SF_FORMAT_AIFF | SF_FORMAT_PCM_16;
    }
    sf_writef_float(OutputFile, buffer.data(), sfinfo.frames);
}

void changeMetadata(const char* outputPath, std::string outoutPathPre, std::string FileFormat, std::vector<int> MetadataTypes, std::vector<std::string> MetadataChanges) {
    // yes, really, files need to be opened AGAIN
    SndfileHandle InputFile(outputPath, SFM_READ);
    if (InputFile.error()) {
        std::cout << "Error opening input file for metadata change" << std::endl;
    }

    outoutPathPre += FileFormat;
    const char* outoutPath = outoutPathPre.c_str();

    SndfileHandle OutputFile(outoutPath, SFM_WRITE, InputFile.format(), InputFile.channels(), InputFile.samplerate());
    if (OutputFile.error()) {
        std::cout << "Error opening output file for metadata change, somehow" << std::endl;
    }

    for (int i = 0; i < 4; i++) {
        if (MetadataChanges[i].length()) {
            OutputFile.setString(MetadataTypes[i], MetadataChanges[i].c_str());
        }
    }

    std::vector<float> buffer(InputFile.frames() * InputFile.channels());
    sf_count_t readCount = InputFile.readf(buffer.data(), InputFile.frames());
    OutputFile.writef(buffer.data(), readCount);

}