#include <school_scores.h>
int main() {
    using schoolScores::verdict;
    for (int i=1; i<5; ++i)
        if (verdict(8,"donut-1-cw").find("SILVER")==std::string::npos) return 1;
    if (verdict(10,"donut-1-cw").find("Badge earned")==std::string::npos) return 2;
    if (verdict(8,"donut-1-cw").find("Badge held")==std::string::npos) return 3;
    verdict(0,"donut-1-cw");
    auto previous = schoolScores::read(&values,"donut-1-cw");
    if (previous.streak!=0 || !previous.gold) return 4;
    if (verdict(9,"figure-eight-1").find("1/5")==std::string::npos) return 5;
    writable=false;
    if (verdict(9,"manji").find("could not be saved")==std::string::npos) return 6;
    return 0;
}
