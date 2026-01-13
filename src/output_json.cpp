#include "output_json.h"
#include <fstream>
#include "third_party/json.hpp"

using nlohmann::json;

void write_output_json(const std::string& path,
                       const std::map<std::string, std::vector<double>>& data,
                       int time_steps,
                       int model,
                       int strategy)
{
    json out;
    
    // Add metadata
    out["meta"] = {
        {"time_steps", time_steps},
        {"model", model},
        {"strategy", strategy}
    };

    // Add all data series
    json series = json::object();
    for (const auto& pair : data) {
        series[pair.first] = pair.second;
    }
    out["series"] = series;

    // Write to file with pretty printing (indent=2)
    std::ofstream f(path);
    if (!f) {
        throw std::runtime_error("Could not open output file: " + path);
    }
    f << out.dump(2);
}
