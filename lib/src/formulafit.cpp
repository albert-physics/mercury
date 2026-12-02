#include "formulafit.h"
#include "json11.hpp"
#include "profileHist.h"

#include <algorithm>
#include <cmath>

void FormulaParameters::Set(const std::string &name, double value)
{
    const auto it = std::find(names.begin(), names.end(), name);
    if (it == names.end()) {
        names.push_back(name);
        values.push_back(value);
    } else {
        values[it - names.begin()] = value;
    }
}

double FormulaParameters::Get(const std::string &name) const
{
    const auto it = std::find(names.begin(), names.end(), name);
    return it != names.end() ? values[it - names.begin()] : nan("");
}

Eigen::VectorXd FormulaParameters::AsVector() const
{
    Eigen::VectorXd vector(values.size());
    for (size_t i=0; i<values.size(); i++)
        vector(i) = values[i];
    return vector;
}

void FormulaParameters::SetFromVector(const Eigen::VectorXd &vector)
{
    for (size_t i=0; i<values.size(); i++)
        values[i] = vector(i);
}

void FormulaParameters::ReadJson(const Json &json)
{
    names.clear();
    values.clear();
    Json::array json_names, json_values;
    if (json["parnames"].is_array())
        json_names = json["parnames"].array_items();
    if (json["parvals"].is_array())
        json_values = json["parvals"].array_items();
    for (size_t i=0; i<json_names.size(); i++) {
        names.push_back(json_names[i].string_value());
        values.push_back(json_values[i].number_value());
    }
}

void FormulaParameters::WriteJson(Json_object &json) const
{
    // names and values are stored as two arrays in the same order
    json["parnames"] = names;
    json["parvals"] = values;
}

BinnedData1D ExtractBinnedData(ProfileHist1D *hist, int nbins)
{
    BinnedData1D binned;
    for (int ix=0; ix<nbins; ix++) {
        double entries = hist->GetBinEntries(ix);
        if (entries > 0.5) {
            binned.x.push_back(hist->GetBinCenterX(ix));
            binned.mean.push_back(hist->GetBinMean(ix));
            binned.weight.push_back(entries);
        }
    }
    return binned;
}
