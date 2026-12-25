#undef NDEBUG

#include <cassert>
#include <cstddef>
#include <cstdio>
#include <initializer_list>
#include <string_view>
#include <vector>

#include <klend_ario/holidays/countries/pe.hh>
#include <klend_ario/holidays/date.hh>
#include <klend_ario/holidays/easter.hh>
#include <klend_ario/holidays/holiday.hh>

using klend_ario::holidays::Date;
using klend_ario::holidays::Holiday;
using klend_ario::holidays::Weekday;
using klend_ario::holidays::kEasterMaxYear;
using klend_ario::holidays::kEasterMinYear;
namespace pe = klend_ario::holidays::countries::pe;

namespace {

struct Expected {
    unsigned month;
    unsigned day;
    Weekday weekday;
    std::string_view name;
};

void assertCalendar(int year, std::initializer_list<Expected> expected) {
    const std::vector<Holiday> holidays = pe::holidaysForYear(year);
    assert(holidays.size() == expected.size());

    std::size_t index = 0;
    for (const Expected& entry : expected) {
        const Holiday& holiday = holidays[index];
        assert(holiday.date == Date::create(year, entry.month, entry.day));
        assert(holiday.date.weekday() == entry.weekday);
        assert(holiday.name == entry.name);
        ++index;
    }
}

bool containsDate(const std::vector<Holiday>& holidays, unsigned month, unsigned day) {
    for (const Holiday& holiday : holidays) {
        if (holiday.date.month() == month && holiday.date.day() == day) {
            return true;
        }
    }
    return false;
}

bool containsName(const std::vector<Holiday>& holidays, std::string_view name) {
    for (const Holiday& holiday : holidays) {
        if (holiday.name == name) {
            return true;
        }
    }
    return false;
}

void testOfficialCalendar2025() {
    // Official calendar (gob.pe / El Peruano), 16 feriados.
    assertCalendar(2025, {
        {1, 1, Weekday::Wednesday, "Año Nuevo"},
        {4, 17, Weekday::Thursday, "Jueves Santo"},
        {4, 18, Weekday::Friday, "Viernes Santo"},
        {5, 1, Weekday::Thursday, "Día del Trabajo"},
        {6, 7, Weekday::Saturday, "Batalla de Arica y Día de la Bandera"},
        {6, 29, Weekday::Sunday, "San Pedro y San Pablo"},
        {7, 23, Weekday::Wednesday, "Día de la Fuerza Aérea del Perú"},
        {7, 28, Weekday::Monday, "Fiestas Patrias"},
        {7, 29, Weekday::Tuesday, "Fiestas Patrias"},
        {8, 6, Weekday::Wednesday, "Batalla de Junín"},
        {8, 30, Weekday::Saturday, "Santa Rosa de Lima"},
        {10, 8, Weekday::Wednesday, "Combate de Angamos"},
        {11, 1, Weekday::Saturday, "Todos los Santos"},
        {12, 8, Weekday::Monday, "Inmaculada Concepción"},
        {12, 9, Weekday::Tuesday, "Batalla de Ayacucho"},
        {12, 25, Weekday::Thursday, "Navidad del Señor"},
    });
}

void testOfficialCalendar2026() {
    assertCalendar(2026, {
        {1, 1, Weekday::Thursday, "Año Nuevo"},
        {4, 2, Weekday::Thursday, "Jueves Santo"},
        {4, 3, Weekday::Friday, "Viernes Santo"},
        {5, 1, Weekday::Friday, "Día del Trabajo"},
        {6, 7, Weekday::Sunday, "Batalla de Arica y Día de la Bandera"},
        {6, 29, Weekday::Monday, "San Pedro y San Pablo"},
        {7, 23, Weekday::Thursday, "Día de la Fuerza Aérea del Perú"},
        {7, 28, Weekday::Tuesday, "Fiestas Patrias"},
        {7, 29, Weekday::Wednesday, "Fiestas Patrias"},
        {8, 6, Weekday::Thursday, "Batalla de Junín"},
        {8, 30, Weekday::Sunday, "Santa Rosa de Lima"},
        {10, 8, Weekday::Thursday, "Combate de Angamos"},
        {11, 1, Weekday::Sunday, "Todos los Santos"},
        {12, 8, Weekday::Tuesday, "Inmaculada Concepción"},
        {12, 9, Weekday::Wednesday, "Batalla de Ayacucho"},
        {12, 25, Weekday::Friday, "Navidad del Señor"},
    });
}

void testOfficialCalendar2024FirstYearWithAricaAndFap() {
    assertCalendar(2024, {
        {1, 1, Weekday::Monday, "Año Nuevo"},
        {3, 28, Weekday::Thursday, "Jueves Santo"},
        {3, 29, Weekday::Friday, "Viernes Santo"},
        {5, 1, Weekday::Wednesday, "Día del Trabajo"},
        {6, 7, Weekday::Friday, "Batalla de Arica y Día de la Bandera"},
        {6, 29, Weekday::Saturday, "San Pedro y San Pablo"},
        {7, 23, Weekday::Tuesday, "Día de la Fuerza Aérea del Perú"},
        {7, 28, Weekday::Sunday, "Fiestas Patrias"},
        {7, 29, Weekday::Monday, "Fiestas Patrias"},
        {8, 6, Weekday::Tuesday, "Batalla de Junín"},
        {8, 30, Weekday::Friday, "Santa Rosa de Lima"},
        {10, 8, Weekday::Tuesday, "Combate de Angamos"},
        {11, 1, Weekday::Friday, "Todos los Santos"},
        {12, 8, Weekday::Sunday, "Inmaculada Concepción"},
        {12, 9, Weekday::Monday, "Batalla de Ayacucho"},
        {12, 25, Weekday::Wednesday, "Navidad del Señor"},
    });
}

void testOfficialCalendar2022BeforeFapAndArica() {
    assertCalendar(2022, {
        {1, 1, Weekday::Saturday, "Año Nuevo"},
        {4, 14, Weekday::Thursday, "Jueves Santo"},
        {4, 15, Weekday::Friday, "Viernes Santo"},
        {5, 1, Weekday::Sunday, "Día del Trabajo"},
        {6, 29, Weekday::Wednesday, "San Pedro y San Pablo"},
        {7, 28, Weekday::Thursday, "Fiestas Patrias"},
        {7, 29, Weekday::Friday, "Fiestas Patrias"},
        {8, 6, Weekday::Saturday, "Batalla de Junín"},
        {8, 30, Weekday::Tuesday, "Santa Rosa de Lima"},
        {10, 8, Weekday::Saturday, "Combate de Angamos"},
        {11, 1, Weekday::Tuesday, "Todos los Santos"},
        {12, 8, Weekday::Thursday, "Inmaculada Concepción"},
        {12, 9, Weekday::Friday, "Batalla de Ayacucho"},
        {12, 25, Weekday::Sunday, "Navidad del Señor"},
    });
}

void testHolidayCountReflectsTheLawsInForce() {
    assert(pe::holidaysForYear(2020).size() == 12);
    assert(pe::holidaysForYear(2021).size() == 12);
    assert(pe::holidaysForYear(2022).size() == 14);
    assert(pe::holidaysForYear(2023).size() == 15);
    assert(pe::holidaysForYear(2024).size() == 16);
    assert(pe::holidaysForYear(2025).size() == 16);
    assert(pe::holidaysForYear(2026).size() == 16);
}

void testHolidaysAddedByLawDoNotLeakIntoEarlierYears() {
    assert(!containsDate(pe::holidaysForYear(2021), 6, 7));
    assert(!containsDate(pe::holidaysForYear(2021), 7, 23));
    assert(!containsDate(pe::holidaysForYear(2021), 8, 6));
    assert(!containsDate(pe::holidaysForYear(2021), 12, 9));

    assert(containsDate(pe::holidaysForYear(2022), 8, 6));
    assert(containsDate(pe::holidaysForYear(2022), 12, 9));
    assert(!containsDate(pe::holidaysForYear(2022), 7, 23));
    assert(!containsDate(pe::holidaysForYear(2022), 6, 7));

    assert(containsDate(pe::holidaysForYear(2023), 7, 23));
    // Law published on 2023-06-15, after June 7.
    assert(!containsDate(pe::holidaysForYear(2023), 6, 7));
    assert(containsDate(pe::holidaysForYear(2024), 6, 7));
}

void testEveryEntryIsAFeriadoOnItsStatutoryDate() {
    for (int year = 2022; year <= 2026; ++year) {
        for (const Holiday& holiday : pe::holidaysForYear(year)) {
            assert(holiday.nonWorking);
            assert(!holiday.observed.has_value());
            assert(holiday.effectiveDate() == holiday.date);
            assert(!holiday.name.empty());
        }
    }
}

void testListsAreChronologicalAndUnique() {
    for (int year = 2020; year <= 2035; ++year) {
        const std::vector<Holiday> holidays = pe::holidaysForYear(year);
        for (std::size_t index = 1; index < holidays.size(); ++index) {
            assert(holidays[index - 1].date < holidays[index].date);
        }
    }
}

void testFebruaryAndSeptemberAreEmptyAndMarchOnlyHasEaster() {
    for (int year = 2020; year <= 2035; ++year) {
        for (const Holiday& holiday : pe::holidaysForYear(year)) {
            assert(holiday.date.month() != 2);
            assert(holiday.date.month() != 9);
            if (holiday.date.month() == 3) {
                assert(holiday.name == "Jueves Santo" ||
                       holiday.name == "Viernes Santo");
            }
        }
    }
}

void testIsHolidayAnswersTrueForFeriados() {
    assert(pe::isHoliday(Date::create(2026, 1, 1)));
    assert(pe::isHoliday(Date::create(2026, 4, 2)));
    assert(pe::isHoliday(Date::create(2026, 4, 3)));
    assert(pe::isHoliday(Date::create(2026, 6, 7)));  // a Sunday feriado
    assert(pe::isHoliday(Date::create(2026, 7, 28)));
    assert(pe::isHoliday(Date::create(2026, 7, 29)));
    assert(pe::isHoliday(Date::create(2026, 12, 25)));
    assert(pe::isHoliday(Date::create(2025, 4, 17)));
}

void testIsHolidayRejectsDiasNoLaborablesAndOrdinaryDays() {
    // Days declared "no laborable" by decreto supremo are not feriados.
    const Date diasNoLaborables[] = {
        Date::create(2026, 1, 2),   // DS puente
        Date::create(2026, 7, 27),  // DS puente before Fiestas Patrias
        Date::create(2026, 11, 2),  // DS puente
        Date::create(2025, 5, 2),   // DS puente
        Date::create(2025, 10, 9),  // DS puente
        Date::create(2024, 12, 30),
        Date::create(2024, 12, 31),
    };
    for (const Date& date : diasNoLaborables) {
        assert(!pe::isHoliday(date));
        assert(!pe::holidayOn(date).has_value());
    }

    // Ordinary dates, including the day before/after real holidays.
    assert(!pe::isHoliday(Date::create(2026, 7, 27)));
    assert(!pe::isHoliday(Date::create(2026, 7, 30)));
    assert(!pe::isHoliday(Date::create(2026, 4, 4)));
    assert(!pe::isHoliday(Date::create(2026, 12, 24)));
}

void testHolidayOnReturnsTheMatchingEntry() {
    const auto holiday = pe::holidayOn(Date::create(2026, 7, 29));
    assert(holiday.has_value());
    assert(holiday->name == "Fiestas Patrias");
    assert(holiday->date == Date::create(2026, 7, 29));

    // Easter Sunday itself is not a holiday.
    assert(!pe::holidayOn(Date::create(2026, 4, 5)).has_value());
}

void testVisitorMatchesTheVectorApi() {
    std::vector<Holiday> visited;
    pe::forEachHoliday(2026, [&visited](const Holiday& holiday) {
        visited.push_back(holiday);
    });
    assert(visited == pe::holidaysForYear(2026));
}

void testOutOfRangeYearsAreEmpty() {
    assert(pe::holidaysForYear(0).empty());
    assert(pe::holidaysForYear(-1).empty());
    assert(pe::holidaysForYear(10000).empty());
}

void testYearsBeforeTheGregorianComputusSkipEasterOnly() {
    const std::vector<Holiday> holidays = pe::holidaysForYear(1500);
    assert(holidays.size() == 10);  // 12 fixed DL 713 dates minus the movable two
    assert(!containsName(holidays, "Jueves Santo"));
    assert(!containsName(holidays, "Viernes Santo"));
    assert(pe::isHoliday(Date::create(1500, 1, 1)));
}

void testProviderMetadata() {
    assert(pe::peru().countryCode() == "PE");
    assert(pe::peru().displayName() == "Perú");
    assert(pe::kCountryCode == "PE");
}

void testEasterEntriesTrackTheComputus() {
    const std::vector<Holiday> holidays = pe::holidaysForYear(2027);
    assert(containsName(holidays, "Jueves Santo"));
    assert(containsName(holidays, "Viernes Santo"));
    assert(pe::isHoliday(Date::create(2027, 3, 25)));  // Easter 2027 is March 28
    assert(pe::isHoliday(Date::create(2027, 3, 26)));

    std::vector<std::string_view> holyWeek;
    for (const Holiday& holiday : holidays) {
        if (holiday.name == "Jueves Santo" || holiday.name == "Viernes Santo") {
            holyWeek.push_back(holiday.name);
        }
    }
    assert(holyWeek.size() == 2);
    assert(holyWeek[0] == "Jueves Santo");
    assert(holyWeek[1] == "Viernes Santo");
}

// Exhaustive C++ invariant sweep: this is the substitute for the executable
// Rust/C++ dump when the Rust toolchain is unavailable.
void testAllSupportedYearsAreConsistent() {
    for (int year = 1; year <= 9999; ++year) {
        const std::vector<Holiday> holidays = pe::holidaysForYear(year);

        const int easterEntries =
            (year >= kEasterMinYear && year <= kEasterMaxYear) ? 2 : 0;
        int expected = 10 + easterEntries;
        if (year >= 2022) {
            expected += 2;  // Batalla de Junín, Batalla de Ayacucho
        }
        if (year >= 2023) {
            expected += 1;  // Día de la Fuerza Aérea del Perú
        }
        if (year >= 2024) {
            expected += 1;  // Batalla de Arica y Día de la Bandera
        }

        assert(holidays.size() == static_cast<std::size_t>(expected));

        int holyWeekCount = 0;
        for (std::size_t index = 0; index < holidays.size(); ++index) {
            const Holiday& holiday = holidays[index];
            assert(holiday.date.year() == year);
            assert(holiday.date.month() >= 1 && holiday.date.month() <= 12);
            assert(holiday.date.day() >= 1);
            assert(holiday.nonWorking);
            assert(!holiday.observed.has_value());
            assert(holiday.effectiveDate() == holiday.date);
            assert(!holiday.name.empty());
            assert(holiday.date.month() != 2 && holiday.date.month() != 9);
            if (index > 0) {
                assert(holidays[index - 1].date < holiday.date);
            }
            if (holiday.name == "Jueves Santo" ||
                holiday.name == "Viernes Santo") {
                ++holyWeekCount;
            }
        }
        assert(holyWeekCount == easterEntries);

        assert(containsDate(holidays, 6, 7) == (year >= 2024));
        assert(containsDate(holidays, 7, 23) == (year >= 2023));
        assert(containsDate(holidays, 8, 6) == (year >= 2022));
        assert(containsDate(holidays, 12, 9) == (year >= 2022));
    }
}

} // namespace

int main() {
    testOfficialCalendar2025();
    testOfficialCalendar2026();
    testOfficialCalendar2024FirstYearWithAricaAndFap();
    testOfficialCalendar2022BeforeFapAndArica();
    testHolidayCountReflectsTheLawsInForce();
    testHolidaysAddedByLawDoNotLeakIntoEarlierYears();
    testEveryEntryIsAFeriadoOnItsStatutoryDate();
    testListsAreChronologicalAndUnique();
    testFebruaryAndSeptemberAreEmptyAndMarchOnlyHasEaster();
    testIsHolidayAnswersTrueForFeriados();
    testIsHolidayRejectsDiasNoLaborablesAndOrdinaryDays();
    testHolidayOnReturnsTheMatchingEntry();
    testVisitorMatchesTheVectorApi();
    testOutOfRangeYearsAreEmpty();
    testYearsBeforeTheGregorianComputusSkipEasterOnly();
    testProviderMetadata();
    testEasterEntriesTrackTheComputus();
    testAllSupportedYearsAreConsistent();

    std::printf("pe_test: all assertions passed\n");
    return 0;
}
