#include <vector>
#include <string>

int myrand(int lo, int hi);
std::string makeFileName(int n, int lo, int hi);

bool saveArray(const std::vector<int>& a, const std::string& filename);
bool loadArray(std::vector<int>& a, const std::string& filename);
bool isSorted(const std::vector<int>& a);

std::vector<int> generateArray(int n, int lo, int hi);
std::vector<int> getOrGenerateArray(int n, int lo, int hi);

void bitwiseSort(std::vector<int>& a);