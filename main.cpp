#include <sndfile.h>
#include <sndfile.hh>
#include <iostream>
#include <vector>
#include <string>
#include "func.h"

int main() {
    // A man chooses, a slave obeys.
    // A man writes code however the hell he wants, a slave obeys C++ principles

    // starting variables
    const char* inputPath;
    std::string inputPathPre;
    const char* outputPath;
    std::string outputPathPre = "C:/Users/RobloxManFaceMug/Desktop/SoundModding/output/result.";
    std::string outoutPathPre = "C:/Users/RobloxManFaceMug/Desktop/SoundModding/output/outoutput/result.";

    float SndVolume = 1.0f;
    std::vector<std::string> MetadataChanges = {"","","","",""};
    std::string FileFormatDec;
    std::string FFSD;       // stands for File Format Specific Decision
    std::string VolumeDec;
    bool MetadataDec = false;
    std::string MDID;       // stands for MetaData Intermediate Decision (i.e. do we change THIS part?)

    // left to right: title, artist, album, date, comment
    std::vector<int> MetadataTypes = {SF_STR_TITLE, SF_STR_ARTIST, SF_STR_ALBUM, SF_STR_DATE, SF_STR_COMMENT};

    SF_INFO sfinfo{};
    
    // calling main menu
    std::vector<std::string> Choices = MainMenu();
    // reading choices from menu
    SndVolume = std::stof(Choices[0]);
    FFSD = Choices[1];
    for (int i = 0; i < 5; i++) {
        MetadataChanges[i] = Choices[i+2];
    }
    inputPathPre = Choices[7];

    inputPath = inputPathPre.c_str();
    outputPathPre += FFSD;
    outputPath = outputPathPre.c_str();

    // opening input file
    SNDFILE* InputFile = sf_open(inputPath, SFM_READ, &sfinfo);
    if (!InputFile) {
        std::cout << "Error opening input file, check paths" << std::endl;
        return 1;
    }

    // opening output file
    SNDFILE* OutputFile = sf_open(outputPath, SFM_WRITE, &sfinfo);
    if (!OutputFile) {
        std::cout << "Error opening output file, somehow, check \"ouput\" folder" << std::endl;
        sf_close(InputFile);
        return 1;
    }

    // MUST be below opening files
    const sf_count_t bufferFrames = 4096;
    std::vector<float> buffer(bufferFrames * sfinfo.channels);

    changeVolume(sfinfo, InputFile, OutputFile, bufferFrames, buffer, SndVolume);
    changeFileType(sfinfo, FFSD, buffer, OutputFile);

    // deinitialization
    sf_close(InputFile);
    sf_close(OutputFile);

    // check for metadata change
    for (int i = 0; i < 4; i++) {
        if (MetadataChanges[i].length()) {
            MetadataDec = true;
            break;
        }
    }
    if (MetadataDec)
        changeMetadata(outputPath, outoutPathPre, FFSD, MetadataTypes, MetadataChanges);

    std::cout << "program finished" << std::endl;

    return 0;
}