#ifndef AnalysisManager_h
#define AnalysisManager_h

#include <vector>
#include <string>

class AnalysisManager
{
public:
    static AnalysisManager* Instance();

    void FillSpectrum(double energy);
    void SaveSpectrum(const std::string& filename);

private:
    AnalysisManager();

    static AnalysisManager* fInstance;

    std::vector<int> fSpectrum;

    double fMinEnergy;
    double fMaxEnergy;
    double fBinWidth;
};

#endif