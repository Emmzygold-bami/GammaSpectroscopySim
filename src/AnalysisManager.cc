#include "AnalysisManager.hh"

#include <fstream>

AnalysisManager* AnalysisManager::fInstance = nullptr;

AnalysisManager* AnalysisManager::Instance()
{
    if (!fInstance)
        fInstance = new AnalysisManager();

    return fInstance;
}

AnalysisManager::AnalysisManager()
{
    fMinEnergy = 0.0;
    fMaxEnergy = 3000.0;      // keV
    fBinWidth  = 1.0;         // 1 keV/channel
    
    int bins = (fMaxEnergy - fMinEnergy) / fBinWidth;
    fSpectrum.resize(bins, 0);
}

void AnalysisManager::FillSpectrum(double energy)
{
    int bin = (energy - fMinEnergy) / fBinWidth;

    if (bin >= 0 && bin < (int)fSpectrum.size())
    {
        fSpectrum[bin]++;
    }
}

void AnalysisManager::SaveSpectrum(const std::string& filename)
{
    std::ofstream out(filename);

    out << "Energy_keV,Counts\n";

    for (size_t i = 0; i < fSpectrum.size(); i++)
    {
        out << i * fBinWidth << "," << fSpectrum[i] << std::endl;
    }

    out.close();
}