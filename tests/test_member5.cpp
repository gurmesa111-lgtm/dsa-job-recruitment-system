#include "ranking_engine.h"
#include "advanced_sorts.h"
#include <cassert>
#include <cstring>
#include <sstream>
#include <iostream>

int main() {
    SortMetrics m;
    assert(!m.comparisons && !m.swaps);
    RankingEngine engine;
    Applicant candidate{};
    candidate.gpa = 4;
    candidate.yearsExperience = 12;
    std::strcpy(candidate.educationLevel, "MSc");
    assert(engine.computeQualificationScore(candidate) == 80);
    JobVacancy job{};
    job.reqSkillCount = 2;
    std::strcpy(job.requiredSkills[0], "SQL");
    std::strcpy(job.requiredSkills[1], "C++");
    candidate.skillCount = 1;
    std::strcpy(candidate.skills[0], "SQL");
    assert(engine.computeQualificationScore(candidate, &job) == 95);
}
