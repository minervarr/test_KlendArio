#undef NDEBUG

#include <cassert>
#include <cstddef>
#include <cstdio>
#include <string_view>
#include <vector>

#include <klend_ario/holidays/countries/pe.hh>
#include <klend_ario/holidays/date.hh>
#include <klend_ario/holidays/holiday.hh>
#include <klend_ario/holidays/registry.hh>

using klend_ario::holidays::Date;
using klend_ario::holidays::Holiday;
using klend_ario::holidays::Weekday;
using klend_ario::holidays::holidaysFor;
using klend_ario::holidays::isHoliday;
using klend_ario::holidays::providerFor;
namespace pe = klend_ario::holidays::countries::pe;

namespace {

struct OfficialEntry {
    unsigned month;
    unsigned day;
    Weekday weekday;
};

struct NonWorkingDay {
    int year;
    unsigned month;
    unsigned day;
};

// National feriados of 2025, exactly as published by gob.pe.
constexpr OfficialEntry kOfficial2025[] = {
    {1, 1, Weekday::Wednesday},
    {4, 17, Weekday::Thursday},  // Jueves Santo
    {4, 18, Weekday::Friday},    // Viernes Santo
    {5, 1, Weekday::Thursday},
    {6, 7, Weekday::Saturday},
    {6, 29, Weekday::Sunday},
    {7, 23, Weekday::Wednesday},
    {7, 28, Weekday::Monday},
    {7, 29, Weekday::Tuesday},
    {8, 6, Weekday::Wednesday},
    {8, 30, Weekday::Saturday},
    {10, 8, Weekday::Wednesday},
    {11, 1, Weekday::Saturday},
    {12, 8, Weekday::Monday},
    {12, 9, Weekday::Tuesday},
    {12, 25, Weekday::Thursday},
};

// National feriados of 2026, exactly as published by gob.pe.
constexpr OfficialEntry kOfficial2026[] = {
    {1, 1, Weekday::Thursday},
    {4, 2, Weekday::Thursday},  // Jueves Santo
    {4, 3, Weekday::Friday},    // Viernes Santo
    {5, 1, Weekday::Friday},
    {6, 7, Weekday::Sunday},
    {6, 29, Weekday::Monday},
    {7, 23, Weekday::Thursday},
    {7, 28, Weekday::Tuesday},
    {7, 29, Weekday::Wednesday},
    {8, 6, Weekday::Thursday},
    {8, 30, Weekday::Sunday},
    {10, 8, Weekday::Thursday},
    {11, 1, Weekday::Sunday},
    {12, 8, Weekday::Tuesday},
    {12, 9, Weekday::Wednesday},
    {12, 25, Weekday::Friday},
};

// Días no laborables — declared by decreto supremo, compensable, and mostly
// public-sector only. They are not holidays and must never be reported.
constexpr NonWorkingDay kDiasNoLaborables[] = {
    {2022, 1, 3},    // DS for the New Year bridge
    {2022, 5, 2},    // DS bridge for Día del Trabajo
    {2023, 10, 9},   // DS bridge for Combate de Angamos
    {2024, 12, 30},  // DS end-of-year bridge
    {2024, 12, 31},  // DS end-of-year bridge
    {2025, 5, 2},    // DS bridge for Día del Trabajo
    {2026, 1, 2},    // DS 075-2026-PCM
    {2026, 7, 27},   // DS 075-2026-PCM
    {2026, 11, 2},   // DS bridge for Todos los Santos
};

void assertAgainstOfficial(int year, const OfficialEntry* official,
                           std::size_t count) {
    const auto holidays = holidaysFor("PE", year);
    assert(holidays.has_value());
    assert(holidays->size() == count);

    for (std::size_t index = 0; index < count; ++index) {
        const Holiday& holiday = (*holidays)[index];
        assert(holiday.date.month() == official[index].month);
        assert(holiday.date.day() == official[index].day);
        assert(holiday.date.weekday() == official[index].weekday);
    }
}

void testGobPeCalendar2025Matches() {
    assertAgainstOfficial(2025, kOfficial2025,
                          sizeof(kOfficial2025) / sizeof(kOfficial2025[0]));
}

void testGobPeCalendar2026Matches() {
    assertAgainstOfficial(2026, kOfficial2026,
                          sizeof(kOfficial2026) / sizeof(kOfficial2026[0]));
}

void testBuiltinProviderIsReachableThroughTheRegistry() {
    const auto* provider = providerFor("PE");
    assert(provider != nullptr);
    assert(provider->countryCode() == "PE");
    assert(provider->displayName() == "Perú");
    assert(provider->holidaysForYear(2026) == pe::holidaysForYear(2026));

    // Case-insensitive lookup of the built-in.
    assert(providerFor("pe") != nullptr);
}

void testDiasNoLaborablesAreNotReportedAsHolidays() {
    for (const NonWorkingDay& nonWorking : kDiasNoLaborables) {
        const Date date =
            Date::create(nonWorking.year, nonWorking.month, nonWorking.day);
        const auto holiday = isHoliday("PE", date);
        assert(holiday.has_value());
        assert(!*holiday);
    }
}

void testDayByDaySweepAgreesWithTheList() {
    for (int year : {2022, 2024, 2025, 2026}) {
        const auto holidays = holidaysFor("PE", year);
        assert(holidays.has_value());

        const Date end = Date::create(year + 1, 1, 1);
        for (Date date = Date::create(year, 1, 1); date < end;
             date = date.addDays(1)) {
            bool expected = false;
            for (const Holiday& holiday : *holidays) {
                if (holiday.date == date) {
                    expected = true;
                }
            }
            const auto actual = isHoliday("PE", date);
            assert(actual.has_value());
            assert(*actual == expected);
        }
    }
}

void testNoHolidayInTheDatabaseLiesOnADiaNoLaborable() {
    // Catches accidental copy/paste of DS bridge dates into the holiday table.
    for (int year = 2022; year <= 2026; ++year) {
        const auto holidays = holidaysFor("PE", year);
        assert(holidays.has_value());
        for (const Holiday& holiday : *holidays) {
            for (const NonWorkingDay& nonWorking : kDiasNoLaborables) {
                const bool same = holiday.date.year() == nonWorking.year &&
                                  holiday.date.month() == nonWorking.month &&
                                  holiday.date.day() == nonWorking.day;
                assert(!same);
            }
        }
    }
}

void testStatutoryDatesAreStableAcrossACentury() {
    for (int year = 2024; year <= 2120; year += 7) {
        const auto holidays = holidaysFor("PE", year);
        assert(holidays.has_value());
        assert(holidays->size() == 16);

        bool hasNewYear = false;
        bool hasLabourDay = false;
        bool hasIndependenceDay = false;
        bool hasSecondIndependenceDay = false;
        bool hasChristmas = false;
        for (const Holiday& holiday : *holidays) {
            hasNewYear = hasNewYear || holiday.date == Date::create(year, 1, 1);
            hasLabourDay = hasLabourDay || holiday.date == Date::create(year, 5, 1);
            hasIndependenceDay =
                hasIndependenceDay || holiday.date == Date::create(year, 7, 28);
            hasSecondIndependenceDay =
                hasSecondIndependenceDay || holiday.date == Date::create(year, 7, 29);
            hasChristmas = hasChristmas || holiday.date == Date::create(year, 12, 25);
        }
        assert(hasNewYear);
        assert(hasLabourDay);
        assert(hasIndependenceDay);
        assert(hasSecondIndependenceDay);
        assert(hasChristmas);
    }
}

} // namespace

int main() {
    testGobPeCalendar2025Matches();
    testGobPeCalendar2026Matches();
    testBuiltinProviderIsReachableThroughTheRegistry();
    testDiasNoLaborablesAreNotReportedAsHolidays();
    testDayByDaySweepAgreesWithTheList();
    testNoHolidayInTheDatabaseLiesOnADiaNoLaborable();
    testStatutoryDatesAreStableAcrossACentury();

    std::printf("pe_official_calendar_test: all assertions passed\n");
    return 0;
}
