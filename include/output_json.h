#ifndef OUTPUT_JSON_H
#define OUTPUT_JSON_H

#include <map>
#include <vector>
#include <string>

void write_output_json(const std::string& path,
                       const std::map<std::string, std::vector<double>>& data,
                       int time_steps,
                       int model,
                       int strategy);

#endif
