#include <algorithm>
#include <iomanip>
#include <iostream>
#include <ostream>
#include <string>
#include <vector>

const double PENALTY_PREFERRED_SLOT = 3.0;
const double PENALTY_OTHER_SLOT = 1.5;
const double BONUS_REJECTED = 2.0;

struct Date {
  int year;
  int month;
  int day;

  std::string toString() const {
    std::string d =
        (day < 10) ? "0" + std::to_string(day) : std::to_string(day);
    std::string m =
        (month < 10) ? "0" + std::to_string(month) : std::to_string(month);
    return d + "." + m + "." + std::to_string(year);
  }

  bool operator==(const Date &other) const {
    return year == other.year && month == other.month && day == other.day;
  }

  bool operator<(const Date &other) const {
    if (year != other.year)
      return year < other.year;
    if (month != other.month)
      return month < other.month;
    return day < other.day;
  }
};

struct TimeSlot {
  Date date;
  int startTime;
  std::string assignedStudentId;

  std::string getTimeString() const {
    int h = startTime / 60;
    int m = startTime % 60;
    std::string hour = (h < 10) ? "0" + std::to_string(h) : std::to_string(h);
    std::string minute = (m < 10) ? "0" + std::to_string(m) : std::to_string(m);
    return hour + ":" + minute;
  }
};

struct StudentRequest {
  std::string id;
  std::string group;
  double rating;
  Date preferredDate;
  int preferredTime;

  StudentRequest(std::string id, std::string group, double rating,
                 Date prefDate = {0, 0, 0}, int prefTime = -1)
      : id(id), group(group), rating(rating), preferredDate(prefDate),
        preferredTime(prefTime) {}
};

struct ConsultationSchedule {
  std::string studentId;
  std::string group;
  Date date;
  int startTime;
  double rating;
  bool isPreferred;
  double penaltyApplied;
};

struct StudentInfo {
  std::string id;
  std::string group;
  double rating;
  Date preferredDate;
  int preferredTime;
};

void generateTimeSlots(std::vector<TimeSlot> &slots) {
  Date dates[] = {{2024, 12, 16},
                  {2024, 12, 17},
                  {2024, 12, 18},
                  {2024, 12, 19},
                  {2024, 12, 20}};
  int timeRanges[][2] = {{600, 625}};

  for (const auto &date : dates) {
    for (const auto &range : timeRanges) {
      for (int t = range[0]; t < range[1]; t += 5) {
        slots.push_back({date, t, ""});
      }
    }
  }
}

void sortRequestsByRating(std::vector<StudentRequest> &requests) {
  std::sort(requests.begin(), requests.end(),
            [](const StudentRequest &a, const StudentRequest &b) {
              if (a.rating != b.rating)
                return a.rating > b.rating;
              return a.id < b.id;
            });
}

std::vector<ConsultationSchedule>
assignConsultations(std::vector<StudentRequest> &requests,
                    std::vector<TimeSlot> &slots) {
  std::vector<ConsultationSchedule> result;

  sortRequestsByRating(requests);

  for (auto it = requests.begin(); it != requests.end();) {
    if (it->preferredTime != -1) {
      bool found = false;
      for (auto &slot : slots) {
        if (slot.assignedStudentId.empty() && slot.date == it->preferredDate &&
            slot.startTime == it->preferredTime) {
          slot.assignedStudentId = it->id;
          result.push_back({it->id, it->group, slot.date, slot.startTime,
                            it->rating, true, PENALTY_PREFERRED_SLOT});
          it = requests.erase(it);
          found = true;
          break;
        }
      }
      if (!found)
        ++it;
    } else {
      ++it;
    }
  }

  for (auto it = requests.begin(); it != requests.end();) {
    bool found = false;
    for (auto &slot : slots) {
      if (slot.assignedStudentId.empty()) {
        slot.assignedStudentId = it->id;
        result.push_back({it->id, it->group, slot.date, slot.startTime,
                          it->rating, false, PENALTY_OTHER_SLOT});
        it = requests.erase(it);
        found = true;
        break;
      }
    }
    if (!found)
      ++it;
  }

  for (auto &req : requests) {
    req.rating += BONUS_REJECTED;
  }

  return result;
}

void printSchedule(const std::vector<StudentInfo> &originalRequests,
                   const std::vector<ConsultationSchedule> &scheduled,
                   const std::vector<StudentRequest> &remainingRequests) {
  std::vector<ConsultationSchedule> sorted = scheduled;
  std::sort(sorted.begin(), sorted.end(),
            [](const ConsultationSchedule &a, const ConsultationSchedule &b) {
              if (!(a.date == b.date))
                return a.date < b.date;
              return a.startTime < b.startTime;
            });

  std::cout << "\n" << std::string(50, '=') << "\n";
  std::cout << "ВХОДНЫЕ ДАННЫЕ\n";
  std::cout << std::string(50, '=') << "\n";
  std::cout << std::left << std::setw(12) << "ID" << std::setw(16) << "Группа"
            << std::setw(19) << "Рейтинг" << std::setw(20) << "Предпочтение\n";
  std::cout << std::string(50, '-') << "\n";

  for (const auto &info : originalRequests) {
    std::string pref = "Нет";
    if (info.preferredTime != -1) {
      pref = info.preferredDate.toString() + " " +
             (info.preferredTime / 60 < 10 ? "0" : "") +
             std::to_string(info.preferredTime / 60) + ":" +
             (info.preferredTime % 60 < 10 ? "0" : "") +
             std::to_string(info.preferredTime % 60);
    }
    std::cout << std::left << std::setw(12) << info.id << std::setw(10)
              << info.group << std::setw(12) << std::fixed
              << std::setprecision(1) << info.rating << std::setw(20) << pref
              << "\n";
  }

  std::cout << "\n" << std::string(81, '=') << "\n";
  std::cout << "ВЫХОДНЫЕ ДАННЫЕ (РАСПИСАНИЕ)\n";
  std::cout << std::string(81, '=') << "\n";
  std::cout << std::left << std::setw(19) << "Дата" << std::setw(17) << "Время"
            << std::setw(12) << "ID" << std::setw(16) << "Группа"
            << std::setw(19) << "Рейтинг" << std::setw(28) << "Тип размещения"
            << std::setw(10) << "Штраф\n";

  std::cout << std::string(81, '-') << "\n";

  int prevDay = sorted.at(0).date.day;
  for (const auto &cs : sorted) {
    std::string status = cs.isPreferred ? "Предпочитаемый" : "Другой слот";
    int h = cs.startTime / 60;
    int m = cs.startTime % 60;
    std::string timeStr = (h < 10 ? "0" : "") + std::to_string(h) + ":" +
                          (m < 10 ? "0" : "") + std::to_string(m);

    if (prevDay != cs.date.day) {
      prevDay = cs.date.day;
      std::cout << std::string(81, '-') << "\n";
    }

    std::cout << std::left << std::setw(15) << cs.date.toString()
              << std::setw(12) << timeStr << std::setw(12) << cs.studentId
              << std::setw(10) << cs.group << std::setw(12) << std::fixed
              << std::setprecision(1) << cs.rating << std::setw(20) << status
              << std::setw(12) << std::fixed << std::setprecision(1)
              << cs.penaltyApplied << "\n";
  }
}

int main() {
  std::vector<TimeSlot> slots;
  generateTimeSlots(slots);

  std::vector<StudentRequest> requests = {
      StudentRequest("S001", "101", 9.2, {2024, 12, 16}, 600),
      StudentRequest("S002", "102", 8.9, {2024, 12, 16}, 605),
      StudentRequest("S003", "103", 9.1, {2024, 12, 17}, 600),
      StudentRequest("S004", "104", 7.8, {2024, 12, 16}, 610),
      StudentRequest("S005", "101", 8.7, {2024, 12, 18}, 600),
      StudentRequest("S006", "102", 9.0, {2024, 12, 17}, 605),
      StudentRequest("S007", "103", 7.5),
      StudentRequest("S008", "104", 8.4, {2024, 12, 19}, 600),
      StudentRequest("S009", "101", 8.2, {2024, 12, 20}, 610),
      StudentRequest("S010", "102", 9.3, {2024, 12, 16}, 615),
      StudentRequest("S011", "103", 6.8),
      StudentRequest("S012", "104", 7.2, {2024, 12, 19}, 605)};

  std::vector<StudentInfo> originalRequests;
  for (const auto &req : requests) {
    originalRequests.push_back(
        {req.id, req.group, req.rating, req.preferredDate, req.preferredTime});
  }

  std::vector<ConsultationSchedule> scheduled =
      assignConsultations(requests, slots);

  printSchedule(originalRequests, scheduled, requests);

  return 0;
}
