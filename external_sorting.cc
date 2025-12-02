#include <algorithm>
#include <deque>
#include <fstream>
#include <iostream>
#include <iterator>
#include <ostream>
#include <queue>
#include <string>
#include <vector>

void CreateInitialRuns(const std::string &infilename,
                       const int num_ways, const int run_size) {
    std::ifstream ifs(infilename);

    int runs = 0;
    do {
        // --------------------
        // Q1.1: Read chunk
        // --------------------
        std::vector<int> arr;
        arr.reserve(run_size);

        int value;
        for (int i = 0; i < run_size && ifs >> value; i++) {
            arr.push_back(value);
        }

        // If somehow we read nothing, break early
        if (arr.empty()) break;

        // --------------------
        // Q1.2: Sort the chunk
        // --------------------
        std::sort(arr.begin(), arr.end());

        // --------------------
        // Q1.3: Write chunk to temp file
        // --------------------
        std::string tempname = infilename + "." + std::to_string(runs);
        std::ofstream ofs(tempname);

        std::copy(arr.begin(), arr.end(),
                  std::ostream_iterator<int>(ofs, " "));

        ofs.close();
    } while (++runs != num_ways);

    ifs.close();
}

void KWayMerge(const std::string &infilename, const int num_ways) {
    // --------------------
    // Q2.1: Open temp files & output file
    // --------------------
    std::vector<std::ifstream> files(num_ways);
    for (int i = 0; i < num_ways; i++) {
        std::string fname = infilename + "." + std::to_string(i);
        files[i].open(fname);
    }

    std::string outname = infilename + ".sorted";
    std::ofstream ofs(outname);

    // --------------------
    // Q2.2: Create min-heap
    // --------------------
    using Node = std::pair<int, int>;  
    // <value, file_index>

    auto cmp = std::greater<Node>();
    std::priority_queue<Node, std::vector<Node>, decltype(cmp)> minHeap(cmp);

    // Load the first number of each run
    for (int i = 0; i < num_ways; i++) {
        int firstVal;
        if (files[i] >> firstVal) {
            minHeap.push({firstVal, i});
        }
    }

    // --------------------
    // Q2.3: Merge loop
    // --------------------
    while (!minHeap.empty()) {
        auto [value, idx] = minHeap.top();
        minHeap.pop();

        // Write smallest value to output
        ofs << value << " ";

        // Replace from same file if more exists
        int nextVal;
        if (files[idx] >> nextVal) {
            minHeap.push({nextVal, idx});
        }
    }

    // Cleanup
    for (auto &f : files) f.close();
    ofs.close();
}

#ifndef NO_MAIN
int main(int argc, char **argv) {
    if (argc != 4) {
        std::cerr << "usage: ./external_sort <input_file>"
                  << "<num_ways> <run_size>" << std::endl;
        return 1;
    }

    std::string infilename{argv[1]};
    int num_ways = atoi(argv[2]);
    int run_size = atoi(argv[3]);

    CreateInitialRuns(infilename, num_ways, run_size);
    KWayMerge(infilename, num_ways);

    return 0;
}
#endif
