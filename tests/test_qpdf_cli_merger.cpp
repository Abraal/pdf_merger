#include "../src/backend/QpdfCliMerger.h"
#include <iostream>

int main() {
    QpdfCliMerger m("qpdf.exe");
    // Basic smoke: constructing and reporting path
    std::cout << "QpdfCliMerger ready" << std::endl;
    return 0;
}
