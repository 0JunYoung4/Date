#include <iostream>

class Date {
	int day_;		// 1부터 31까지
	int month_;		// 1부터 12까지
	int year_;
public:
	void SetDate(int year, int month, int day);
	void AddDay(int inc);
	void AddMonth(int inc);
	void AddYear(int inc);

	int GetCurrentMonthTotalDays(int year, int month);		// 해당 월의 총 일 수를 구한다.

	void ShowDate();
};

void Date::SetDate(int year, int month, int day) {
	year_ = year;
	month_ = month;
	day_ = day;
}

int Date::GetCurrentMonthTotalDays(int year, int month) {
	static int month_day[12]{ 31,28,31,30,31,30,31,31,30,31,30,31 };
	if (month != 2) {
		return month_day[month - 1];
	}	// 2월이 아니라면 기본값을 리턴
	else if (year % 4 == 0 && year % 100 != 0) {
		return 29;		// 윤년이면
	}
	else {
		return 28;
	}
}


void Date::AddDay(int inc) {
	while (true) {
		// 현재 달의 총 일수
		int current_month_total_days = GetCurrentMonthTotalDays(year_, month_);

		// 같은 달 안에 들어온다면
		if (day_ + inc <= current_month_total_days) {
			day_ += inc;
			return;
		}
		else {
			// 다음달로 넘어가야한다.
			inc -= (current_month_total_days - day_ + 1);
			day_ = 1;
			AddMonth(1);
		}
	}
}


void Date::AddMonth(int inc) {
	AddYear((month_ + inc-1) / 12);		// 12가 됐을때 년도가 올라가면 안되므로 -1
	month_ = month_ + inc % 12;
	month_ = (month_ == 12 ? 12 : month_ % 12);		// month_의 값 범위를 1~12로 제한
}

void Date::AddYear(int inc) {
	year_ += inc;
}

void Date::ShowDate() {
	std::cout << "오늘은 " << year_ << "년 " << month_ << "월 " << day_ << "일 입니다." << std::endl;
}

int main() {
	Date day;
	day.SetDate(2025, 12, 3);
	day.ShowDate();
	
	int num;
	int user;
	std::cout << "어떤걸 하시겠습니까?: " << std::endl;
	std::cout << "1. 년도 추가하기." << std::endl << "2. 달 추가하기." << std::endl << "3. 날 추가하기." << std::endl << "4. 날짜 보기" << std::endl;
	std::cin >> user;

	switch (user) {
	case 1:
		std::cout << "추가할 년도를 입력하시오: ";
		std::cin >> num;
		day.AddYear(num);
		break;
	case 2:
		std::cout << "추가할 달을 입력하시오: ";
		std::cin >> num;
		day.AddMonth(num);
		break;
	case 3:
		std::cout << "추가할 날을 입력하시오: ";
		std::cin >> num;
		day.AddDay(num);
		break;
	case 4:
		day.ShowDate();
		break;
	default:
		std::cout << "올바르지 않는 입력값 입니다." ;
		break;
	}


}