#include <vector>

struct demo_t {
    std::vector<int> k;

    demo_t(int i, size_t size) {
        for(int it = 0; it < size; it++) {
            k.push_back(i);
        }
    }
};
std::ostream& operator<<(std::ostream&out, demo_t d) {
    out << "Size: " << d.k.size();
    return out;
}