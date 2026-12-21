#include <sndfile.h>
#include <sndfile.hh>
#include <iostream>
#include <vector>
#include <string>
#include "func.h"

int main() {

    // starting variables
    const char* inputPath = "C:/Users/RobloxManFaceMug/Desktop/SoundModding/input/yippee.wav";
    std::string outputPathPre = "C:/Users/RobloxManFaceMug/Desktop/SoundModding/output/yippee.";
    const char* outputPath;
    std::string outoutPathPre = "C:/Users/RobloxManFaceMug/Desktop/SoundModding/output/outoutput/yippee.";

    float SndVolume = 1.0f;
    std::string FileFormatDec;
    std::string FFSD;       // stands for File Format Specific Decision
    std::string VolumeDec;
    std::string MetadataDec;
    std::string MDID;       // stands for MetaData Intermediate Decision (i.e. do we change THIS part?)

    SF_INFO sfinfo{};
    
    // opening input file
    SNDFILE* InputFile = sf_open(inputPath, SFM_READ, &sfinfo);
    if (!InputFile) {
        std::cout << "Error opening input file" << std::endl;
        return 1;
    }

    // LtR: volume, format, title, artist, album, date, comment
    std::vector<std::string> Choices = MainMenu();
    for (int i = 0; i < 7; i++) {
        std::cout << Choices[i] << std::endl;
    }
    //

    // presenting options
    // file's format
    std::cout << "change file format? (Y/N): ";
    std::cin >> FileFormatDec;
    if ((FileFormatDec == "Y") || (FileFormatDec == "y")) {
        std::cout << "choose filetype (wav, flac, ogg, mp3, aiff): ";
        std::cin >> FFSD;
        if ((FFSD == "WAV") || (FFSD == "wav") || 
        (FFSD == "FLAC") || (FFSD == "flac") || 
        (FFSD == "OGG") || (FFSD == "ogg") || 
        (FFSD == "MP3") || (FFSD == "mp3") || 
        (FFSD == "AIFF") || (FFSD == "aiff")) {
            outputPathPre += FFSD;
        }
        else {
            std::cout << "incorrect format, converting to wav as a backup" << std::endl;
            outputPathPre += "wav";
        }
    }
    else {
        outputPathPre += "wav";
    }

    // file's volume
    std::cout << "change volume? (Y/N): ";
    std::cin >> VolumeDec;
    if ((VolumeDec == "Y") || (VolumeDec == "y")) {
        std::cout << "input volume multiplier: ";
        std::cin >> SndVolume; 
    }

    // file's metadata
    // left to right: title, artist, album, date, comment
    std::vector<std::string> MetadataChanges = {"","","","",""};
    std::vector<int> MetadataTypes = {SF_STR_TITLE, SF_STR_ARTIST, SF_STR_ALBUM, SF_STR_DATE, SF_STR_COMMENT};

    std::cout << "change metadata? (Y/N): ";
    std::cin >> MetadataDec;
    if ((MetadataDec == "Y") || (MetadataDec == "y")) {
        std::cout << "change title? (Y/N): ";
        std::cin >> MDID;
        if ((MDID == "Y") || (MDID == "y")) {
            std::cout << "input new title: ";
            std::cin >> MetadataChanges[0];
        }
        std::cout << "change artist? (Y/N): ";
        std::cin >> MDID;
        if ((MDID == "Y") || (MDID == "y")) {
            std::cout << "input new artist: ";
            std::cin >> MetadataChanges[1];
        }
        std::cout << "change album? (Y/N): ";
        std::cin >> MDID;
        if ((MDID == "Y") || (MDID == "y")) {
            std::cout << "input new album: ";
            std::cin >> MetadataChanges[2];
        }
        std::cout << "change date? (Y/N): ";
        std::cin >> MDID;
        if ((MDID == "Y") || (MDID == "y")) {
            std::cout << "input new date: ";
            std::cin >> MetadataChanges[3];
        }
        std::cout << "add a comment? (Y/N): ";
        std::cin >> MDID;
        if ((MDID == "Y") || (MDID == "y")) {
            std::cout << "input a comment: ";
            std::cin >> MetadataChanges[4];
        }
    }

    outputPath = outputPathPre.c_str();

    // opening output file
    SNDFILE* OutputFile = sf_open(outputPath, SFM_WRITE, &sfinfo);
    if (!OutputFile) {
        std::cout << "Error opening output file, somehow" << std::endl;
        sf_close(InputFile);
        return false;
    }

    // MUST be below opening files
    const sf_count_t bufferFrames = 4096;
    std::vector<float> buffer(bufferFrames * sfinfo.channels);

    changeVolume(sfinfo, InputFile, OutputFile, bufferFrames, buffer, SndVolume);
    changeFileType(sfinfo, FFSD, buffer, OutputFile);

    // deinitialization
    sf_close(InputFile);
    sf_close(OutputFile);
    if ((MetadataDec == "Y") || (MetadataDec == "y"))
        changeMetadata(outputPath, outoutPathPre, FFSD, MetadataTypes, MetadataChanges);

    std::cout << "program finished" << std::endl;

    return 0;
}