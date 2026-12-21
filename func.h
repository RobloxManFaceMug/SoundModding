#ifndef FUNC_H
#define FUNC_H
#include <sndfile.h>
#include <sndfile.hh>
#include <vector>
#include <string>

void changeVolume(SF_INFO &sfinfo, SNDFILE* InputFile, SNDFILE* OutputFile, const sf_count_t bufferFrames, std::vector<float> buffer, float SoundDiff);
void changeFileType(SF_INFO sfinfo ,std::string FileFormat, std::vector<float> buffer, SNDFILE* OutputFile);
void changeMetadata(const char* outputPath, std::string outoutPathPre, std::string FileFormat, std::vector<int> MetadataTypes, std::vector<std::string> MetadataChanges);
std::vector<std::string> MainMenu();

#endif