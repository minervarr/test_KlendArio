#undef NDEBUG

#include <algorithm>
#include <array>
#include <cassert>
#include <cstdio>
#include <sstream>
#include <stdexcept>
#include <string>

#include <klend_ario/holidays/date.hh>

using klend_ario::holidays::Date;
using klend_ario::holidays::Weekday;

// The value types rely on std::optional being usable in constant expressions
// under C++17; these assertions fail the build early if libstdc++/libc++ does
// not provide that.
static_assert(Date::isLeapYear(2024));
static_assert(!Date::isLeapYear(1900));
static_assert(Date::daysInMonth(2024, 2) == 29);
static_assert(Date::fromYmd(2024, 2, 29).has_value());
static_assert(!Date::fromYmd(2025, 2, 29).has_value());
static_assert(Date::create(2026, 7, 28).weekday() == Weekday::Tuesday);
static_assert(Date::create(2026, 7, 28).toJulianDay() > 0);

static void testLeapYears() {
    assert(!Date::isLeapYear(1900));
    assert(Date::isLeapYear(2000));
    assert(Date::isLeapYear(2024));
    assert(!Date::isLeapYear(2025));
    assert(!Date::isLeapYear(2100));
}

static void testDaysInMonth() {
    assert(Date::daysInMonth(2025, 1) == 31);
    assert(Date::daysInMonth(2025, 2) == 28);
    assert(Date::daysInMonth(2024, 2) == 29);
    assert(Date::daysInMonth(2025, 4) == 30);
    assert(Date::daysInMonth(2025, 12) == 31);
    assert(Date::daysInMonth(2025, 13) == 0);
    assert(Date::daysInMonth(2025, 0) == 0);
}

static void testInvalidDatesAreRejected() {
    assert(!Date::fromYmd(2025, 2, 29).has_value());
    assert(!Date::fromYmd(2024, 2, 30).has_value());
    assert(!Date::fromYmd(2025, 4, 31).has_value());
    assert(!Date::fromYmd(2025, 0, 1).has_value());
    assert(!Date::fromYmd(2025, 13, 1).has_value());
    assert(!Date::fromYmd(2025, 1, 0).has_value());
    assert(!Date::fromYmd(0, 1, 1).has_value());
    assert(!Date::fromYmd(10000, 1, 1).has_value());
    assert(Date::fromYmd(2024, 2, 29).has_value());
}

static void testCreateThrowsOnInvalidDate() {
    bool threw = false;
    try {
        (void)Date::create(2025, 2, 29);
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    assert(threw);
}

static void testWeekdayAnchors() {
    // Well-known anchors (proleptic Gregorian).
    assert(Date::create(1970, 1, 1).weekday() == Weekday::Thursday);
    assert(Date::create(2000, 1, 1).weekday() == Weekday::Saturday);
    assert(Date::create(2025, 1, 1).weekday() == Weekday::Wednesday);
    assert(Date::create(2026, 7, 28).weekday() == Weekday::Tuesday);
    assert(Date::create(2026, 10, 11).weekday() == Weekday::Sunday);
    assert(Date::create(2024, 2, 29).weekday() == Weekday::Thursday);
    assert(Date::create(1, 1, 1).weekday() == Weekday::Monday);
}

static void testWeekendDetection() {
    assert(Date::create(2026, 10, 11).isWeekend());  // Sunday
    assert(Date::create(2026, 10, 10).isWeekend());  // Saturday
    assert(!Date::create(2026, 10, 9).isWeekend());  // Friday
    assert(klend_ario::holidays::isWeekend(Weekday::Sunday));
    assert(!klend_ario::holidays::isWeekend(Weekday::Friday));
}

static void testWeekdayNames() {
    assert(klend_ario::holidays::weekdayName(Date::create(2025, 1, 1).weekday()) ==
           "Wednesday");
    assert(klend_ario::holidays::weekdayNameEs(Date::create(2025, 1, 1).weekday()) ==
           "miércoles");
    assert(klend_ario::holidays::weekdayNameEs(Weekday::Saturday) == "sábado");
    assert(klend_ario::holidays::weekdayName(Weekday::Saturday) == "Saturday");
}

static void testDayOfYear() {
    assert(Date::create(2025, 1, 1).dayOfYear() == 1);
    assert(Date::create(2025, 12, 31).dayOfYear() == 365);
    assert(Date::create(2024, 12, 31).dayOfYear() == 366);
    assert(Date::create(2024, 3, 1).dayOfYear() == 61);
    assert(Date::create(2025, 3, 1).dayOfYear() == 60);
}

static void testJulianDayRoundTrip() {
    // 2000-01-01 is JDN 2451545.
    assert(Date::create(2000, 1, 1).toJulianDay() == 2451545);

    const Date base = Date::create(1899, 12, 20);
    const std::int64_t baseJdn = base.toJulianDay();
    for (int offset = 0; offset < 3000; ++offset) {
        const Date date = base.addDays(offset);
        const auto roundTrip =
            Date::fromJulianDay(baseJdn + static_cast<std::int64_t>(offset));
        assert(roundTrip.has_value());
        assert(*roundTrip == date);
    }
}

static void testAddDaysBoundaries() {
    assert(Date::create(2025, 1, 1).addDays(-1) == Date::create(2024, 12, 31));
    assert(Date::create(2024, 2, 28).addDays(1) == Date::create(2024, 2, 29));
    assert(Date::create(2025, 2, 28).addDays(1) == Date::create(2025, 3, 1));
    assert(Date::create(2025, 12, 31).addDays(1) == Date::create(2026, 1, 1));
    assert(Date::create(2025, 4, 20).addDays(-3) == Date::create(2025, 4, 17));

    assert(!Date::create(1, 1, 1).checkedAddDays(-1).has_value());
    assert(!Date::create(9999, 12, 31).checkedAddDays(1).has_value());

    bool threwLow = false;
    try {
        (void)Date::create(1, 1, 1).addDays(-1);
    } catch (const std::out_of_range&) {
        threwLow = true;
    }
    assert(threwLow);

    bool threwHigh = false;
    try {
        (void)Date::create(9999, 12, 31).addDays(1);
    } catch (const std::out_of_range&) {
        threwHigh = true;
    }
    assert(threwHigh);
}

static void testOrdering() {
    std::array<Date, 4> dates = {
        Date::create(2026, 1, 1),
        Date::create(2025, 12, 31),
        Date::create(2025, 12, 8),
        Date::create(2026, 1, 2),
    };
    std::sort(dates.begin(), dates.end());
    assert(dates[0] == Date::create(2025, 12, 8));
    assert(dates[1] == Date::create(2025, 12, 31));
    assert(dates[2] == Date::create(2026, 1, 1));
    assert(dates[3] == Date::create(2026, 1, 2));
}

static void testFormattingAndComparisons() {
    const Date date = Date::create(2026, 4, 5);
    assert(date.toString() == "2026-04-05");
    assert((date.year() == 2026 && date.month() == 4 && date.day() == 5));

    std::ostringstream stream;
    stream << date;
    assert(stream.str() == "2026-04-05");

    const Date later = Date::create(2026, 4, 6);
    assert(date == Date::create(2026, 4, 5));
    assert(date != later);
    assert(date < later);
    assert(date <= later);
    assert(date <= Date::create(2026, 4, 5));
    assert(later > date);
    assert(later >= date);
    assert(later >= Date::create(2026, 4, 6));
}

int main() {
    testLeapYears();
    testDaysInMonth();
    testInvalidDatesAreRejected();
    testCreateThrowsOnInvalidDate();
    testWeekdayAnchors();
    testWeekendDetection();
    testWeekdayNames();
    testDayOfYear();
    testJulianDayRoundTrip();
    testAddDaysBoundaries();
    testOrdering();
    testFormattingAndComparisons();

    std::printf("date_test: all assertions passed\n");
    return 0;
}
