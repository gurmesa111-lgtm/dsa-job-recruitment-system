#include "ranking_engine.h"
#include <cmath>
#include <cstring>
#include <stdexcept>

static int bonus(const char* level) {
    if (!std::strncmp(level, "PhD", 30)) return 15;
    if (!std::strncmp(level, "MSc", 30)) return 10;
    if (!std::strncmp(level, "BSc", 30)) return 5;
    if (!std::strncmp(level, "Diploma", 30)) return 2;
    return 0;
}

// O(required skills * applicant skills) time, O(1) space.
double RankingEngine::computeQualificationScore(const Applicant& applicant, const JobVacancy* vacancy) const {
    int required = 0;
    if (vacancy != nullptr) required = vacancy->reqSkillCount;
    if (!std::isfinite(applicant.gpa) || applicant.gpa < 0 || applicant.gpa > 4 || applicant.yearsExperience < 0 ||
        applicant.skillCount < 0 || applicant.skillCount > MAX_SKILLS || required < 0 || required > MAX_SKILLS)
        throw std::invalid_argument("Invalid applicant or vacancy data");
    int matches = 0;
    for (int i = 0; i < required; ++i) {
        if (!vacancy->requiredSkills[i][0]) continue;
        for (int j = 0; j < applicant.skillCount; ++j) {
            if (!std::strncmp(vacancy->requiredSkills[i], applicant.skills[j], 30)) {
                ++matches;
                break;
            }
        }
    }
    double fraction = 0;
    if (required > 0) fraction = double(matches) / required;
    int years = applicant.yearsExperience;
    if (years > 10) years = 10;
    return applicant.gpa / 4 * 40 + years * 3 + bonus(applicant.educationLevel) + fraction * 30;
}
