// Copyright 2026 Aanya

#include <iostream>
#include <fstream>
#include <regex>
#include <string>
#include <boost/date_time/posix_time/posix_time.hpp>

using std::string;
using std::ifstream;
using std::ofstream;
using std::getline;
using std::regex;
using std::smatch;
using std::regex_search;
using std::cerr;

using boost::posix_time::ptime;
using boost::posix_time::time_duration;
using boost::posix_time::time_from_string;

ptime parse_time(const string& ts) {
    return time_from_string(ts);
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cerr << "Usage: ./ps7 <logfile>\n";
        return 1;
    }

    string inputFile = argv[1];
    ifstream in(inputFile);
    if (!in) {
        cerr << "Error opening file\n";
        return 1;
    }

    string line;
    int lineNum = 0;

    // DO NOT OVER-TIGHTEN THESE
    regex startRegex(R"((\d{4}-\d{2}-\d{2} \d{2}:\d{2}:\d{2}).*server started)");
    regex endRegex(R"((\d{4}-\d{2}-\d{2} \d{2}:\d{2}:\d{2}).*AbstractConnector:Started SelectChannelConnector)");

    bool bootActive = false;
    int startLine = 0;
    string startTimeStr;
    ptime startTime;

    int totalBoots = 0;
    int completedBoots = 0;

    // count lines
    while (getline(in, line)) {
        lineNum++;
    }

    in.clear();
    in.seekg(0);

    ofstream out(inputFile + ".rpt");

    out << "Device Boot Report\n\n";
    out << "InTouch log file: " << inputFile << "\n";
    out << "Lines Scanned: " << lineNum << "\n\n";

    lineNum = 0;

    while (getline(in, line)) {
        lineNum++;

        smatch match;

        // START
        if (regex_search(line, match, startRegex)) {

            // ONLY accept valid starts (this is the key fix)
            if (line.find("(log.c.") != string::npos) {

                if (bootActive) {
                    out << "**** Incomplete boot ****\n";
                }

                bootActive = true;
                totalBoots++;

                startLine = lineNum;
                startTimeStr = match[1];
                startTime = parse_time(startTimeStr);

                out << "\n=== Device boot ===\n";
                out << startLine << "(" << inputFile << "): "
                    << startTimeStr << " Boot Start\n";
            }
        }

        // END
        else if (regex_search(line, match, endRegex)) {

            if (bootActive) {
                string endTimeStr = match[1];
                ptime endTime = parse_time(endTimeStr);

                time_duration diff = endTime - startTime;

                out << lineNum << "(" << inputFile << "): "
                    << endTimeStr << " Boot Complete\n";

                out << "\tBoot Time: "
                    << diff.total_milliseconds() << "ms\n";

                completedBoots++;
                bootActive = false;
            }
        }
    }

    if (bootActive) {
        out << "**** Incomplete boot ****\n";
    }

    out << "\nDevice boot count: initiated = "
        << totalBoots << ", completed: "
        << completedBoots;

    in.close();
    out.close();

    return 0;
}
