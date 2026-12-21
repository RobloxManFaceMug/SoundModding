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
        std::cout << "Error opening input file for metadata change, check \"ouput\" folder" << std::endl;
    }

    outoutPathPre += FileFormat;
    const char* outoutPath = outoutPathPre.c_str();

    SndfileHandle OutputFile(outoutPath, SFM_WRITE, InputFile.format(), InputFile.channels(), InputFile.samplerate());
    if (OutputFile.error()) {
        std::cout << "Error opening output file for metadata change, somehow, check \"outouput\" folder" << std::endl;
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

// this is the worst one yet, just look away
std::vector<std::string> MainMenu() {
    std::vector<std::string> ReturnValues = {"","","","","","","",""};     // LtR: volume, format, title, artist, album, date, comment, inputPath
    std::string choice;
    std::string FileFormat = "wav";
    std::string SndVolume = "1";
    std::string inputPath;
    std::string outputPathPre = "C:/Users/RobloxManFaceMug/Desktop/SoundModding/output/yippee.";
    std::vector<std::string> MetadataChanges = {"","","","",""};
    std::string MDID;       // stands for MetaData Intermediate Decision (i.e. do we change THIS part?)
    bool NotQuit = true;

    std::cout << "Enter path to the desired file including the extention, ex: \"C:/MyFolder/sound.wav\": ";
    std::cin >> inputPath;

    while(true) {
        std::cout << "Enter file's changes (volume, format, metadata, path, result): ";
        std::cin >> choice;

        // choose volume
        if ((choice == "volume") || (choice == "Volume")) {
            std::cout << "input volume multiplier: ";
            std::cin >> SndVolume;
        }

        // choose format
        else if ((choice == "format") || (choice == "Format")) {

            std::cout << "choose filetype (wav, flac, ogg, mp3, aiff): ";
            std::cin >> FileFormat;

            if ((FileFormat == "WAV") || (FileFormat == "wav") || 
                (FileFormat == "FLAC") || (FileFormat == "flac") || 
                (FileFormat == "OGG") || (FileFormat == "ogg") || 
                (FileFormat == "MP3") || (FileFormat == "mp3") || 
                (FileFormat == "AIFF") || (FileFormat == "aiff")) {
                outputPathPre += FileFormat;
            }
            else {
                std::cout << "invalid format, converting to wav as a backup" << std::endl;
                FileFormat = "wav";
            }
        }

        // choose metadata
        else if (((choice == "metadata") || (choice == "Metadata") || (choice == "MetaData"))) {
            std::cout << "type \"quit\" to go back" << std::endl;
            for(int i = 0; i < 1; i++) {
                std::cout << "change title? (Y/N): ";
                std::cin >> MDID;
                // is there a better way? yes. Do I care anymore? not at all.
                if (MDID == "quit")
                    break;
                if ((MDID == "Y") || (MDID == "y")) {
                    std::cout << "input new title: ";
                    std::cin >> MetadataChanges[0];
                }
                std::cout << "change artist? (Y/N): ";
                std::cin >> MDID;
                if (MDID == "quit")
                    break;
                if ((MDID == "Y") || (MDID == "y")) {
                    std::cout << "input new artist: ";
                    std::cin >> MetadataChanges[1];
                }
                std::cout << "change album? (Y/N): ";
                std::cin >> MDID;
                if (MDID == "quit")
                    break;
                if ((MDID == "Y") || (MDID == "y")) {
                    std::cout << "input new album: ";
                    std::cin >> MetadataChanges[2];
                }
                std::cout << "change date? (Y/N): ";
                std::cin >> MDID;
                if (MDID == "quit")
                    break;
                if ((MDID == "Y") || (MDID == "y")) {
                    std::cout << "input new date: ";
                    std::cin >> MetadataChanges[3];
                }
                std::cout << "add a comment? (Y/N): ";
                std::cin >> MDID;
                if (MDID == "quit")
                    break;
                if ((MDID == "Y") || (MDID == "y")) {
                    std::cout << "input a comment: ";
                    std::cin >> MetadataChanges[4];
                }
            }
        }

        //choose new path
        else if ((choice == "path") || (choice == "Path")) {
            std::cout << "Enter path to the desired file including the extention, ex: \"C:/MyFolder/sound.wav\": ";
            std::cin >> inputPath;
        }

        //choose to finish
        else if ((choice == "result") || (choice == "Result")) {
            ReturnValues[0] = SndVolume;
            ReturnValues[1] = FileFormat;
            for (int i = 0; i < 5; i++) {
                ReturnValues[i+2] = MetadataChanges[i];
            }
            ReturnValues[7] = inputPath;
            return ReturnValues;
        }

        else {
            std::cout << "invalid option" << std::endl;
        }
    }    
}