#undef NDEBUG

#include <cassert>
#include <cstdio>

#include <klend_ario/holidays/date.hh>
#include <klend_ario/holidays/easter.hh>

using klend_ario::holidays::Date;
using klend_ario::holidays::Weekday;
using klend_ario::holidays::easterSunday;
using klend_ario::holidays::goodFriday;
using klend_ario::holidays::holyThursday;
using klend_ario::holidays::kEasterMaxYear;
using klend_ario::holidays::kEasterMinYear;

static void testKnownEasterSundays() {
    // Reference values from the Gregorian computus (2000-2035 plus edge cases).
    struct Reference {
        int year;
        const char* date;
    };
    constexpr Reference kReferences[] = {
        {2000, "2000-04-23"}, {2001, "2001-04-15"}, {2002, "2002-03-31"},
        {2003, "2003-04-20"}, {2004, "2004-04-11"}, {2005, "2005-03-27"},
        {2006, "2006-04-16"}, {2007, "2007-04-08"}, {2008, "2008-03-23"},
        {2009, "2009-04-12"}, {2010, "2010-04-04"}, {2011, "2011-04-24"},
        {2012, "2012-04-08"}, {2013, "2013-03-31"}, {2014, "2014-04-20"},
        {2015, "2015-04-05"}, {2016, "2016-03-27"}, {2017, "2017-04-16"},
        {2018, "2018-04-01"}, {2019, "2019-04-21"}, {2020, "2020-04-12"},
        {2021, "2021-04-04"}, {2022, "2022-04-17"}, {2023, "2023-04-09"},
        {2024, "2024-03-31"}, {2025, "2025-04-20"}, {2026, "2026-04-05"},
        {2027, "2027-03-28"}, {2028, "2028-04-16"}, {2029, "2029-04-01"},
        {2030, "2030-04-21"}, {2031, "2031-04-13"}, {2032, "2032-03-28"},
        {2033, "2033-04-17"}, {2034, "2034-04-09"}, {2035, "2035-03-25"},
        {2038, "2038-04-25"},  // latest possible Easter
        {1943, "1943-04-25"},
        {2285, "2285-03-22"},  // earliest possible Easter
    };

    for (const Reference& reference : kReferences) {
        assert(easterSunday(reference.year).toString() == reference.date);
    }
}

static void testEasterWindowAndWeekday() {
    for (int year = kEasterMinYear; year <= kEasterMaxYear; ++year) {
        const Date date = easterSunday(year);
        assert(date.year() == year);
        assert((date.month() == 3 && date.day() >= 22) ||
               (date.month() == 4 && date.day() <= 25));
        assert(date.weekday() == Weekday::Sunday);
    }
}

static void testHolyWeekOffsets() {
    assert(holyThursday(2025).toString() == "2025-04-17");
    assert(goodFriday(2025).toString() == "2025-04-18");
    assert(holyThursday(2026).toString() == "2026-04-02");
    assert(goodFriday(2026).toString() == "2026-04-03");
    assert(holyThursday(2024).toString() == "2024-03-28");
    assert(goodFriday(2024).toString() == "2024-03-29");

    for (int year = kEasterMinYear; year <= kEasterMaxYear; ++year) {
        assert(holyThursday(year).addDays(1) == goodFriday(year));
        assert(goodFriday(year).addDays(2) == easterSunday(year));
        assert(holyThursday(year).weekday() == Weekday::Thursday);
        assert(goodFriday(year).weekday() == Weekday::Friday);
    }
}

int main() {
    testKnownEasterSundays();
    testEasterWindowAndWeekday();
    testHolyWeekOffsets();

    std::printf("easter_test: all assertions passed\n");
    return 0;
}
