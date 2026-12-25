#undef NDEBUG

#include <algorithm>
#include <array>
#include <cassert>
#include <cstdio>
#include <sstream>

#include <klend_ario/holidays/date.hh>
#include <klend_ario/holidays/holiday.hh>

using klend_ario::holidays::Date;
using klend_ario::holidays::Holiday;

static void testConstructorsAndFlags() {
    const Holiday feriado =
        Holiday(Date::create(2026, 7, 28), "Fiestas Patrias");
    assert(feriado.nonWorking);
    assert(!feriado.observed.has_value());
    assert(feriado.effectiveDate() == Date::create(2026, 7, 28));

    const Holiday bridge = Holiday::nonWorkingDay(
        Date::create(2026, 7, 27), "Día no laborable (sector público)");
    assert(!bridge.nonWorking);

    const Holiday cleared = feriado.asNonWorkingDay();
    assert(!cleared.nonWorking);
    assert(cleared.date == feriado.date);
    assert(cleared.name == feriado.name);
}

static void testObservedDateWinsOverStatutoryDate() {
    const Holiday holiday =
        Holiday(Date::create(2026, 6, 29), "San Pedro y San Pablo")
            .withObserved(Date::create(2026, 7, 6));
    assert(holiday.effectiveDate() == Date::create(2026, 7, 6));
    assert(holiday.isOn(Date::create(2026, 6, 29)));
    assert(holiday.isOn(Date::create(2026, 7, 6)));
    assert(!holiday.isOn(Date::create(2026, 7, 7)));
}

static void testIsOnOnlyStatutoryDateWithoutObserved() {
    const Holiday holiday = Holiday(Date::create(2026, 1, 1), "Año Nuevo");
    assert(holiday.isOn(Date::create(2026, 1, 1)));
    assert(!holiday.isOn(Date::create(2026, 1, 2)));
    assert(!holiday.isOn(Date::create(2025, 1, 1)));
}

static void testTextOutput() {
    const Holiday feriado = Holiday(Date::create(2026, 1, 1), "Año Nuevo");
    assert(feriado.toString() == "2026-01-01 Año Nuevo");

    const Holiday bridge =
        Holiday::nonWorkingDay(Date::create(2026, 1, 2), "Puente");
    assert(bridge.toString() == "2026-01-02 Puente [día no laborable]");

    const Holiday shifted =
        Holiday(Date::create(2026, 6, 29), "San Pedro y San Pablo")
            .withObserved(Date::create(2026, 7, 6));
    assert(shifted.toString() ==
           "2026-06-29 San Pedro y San Pablo (observado el 2026-07-06)");

    std::ostringstream stream;
    stream << feriado;
    assert(stream.str() == "2026-01-01 Año Nuevo");
}

static void testSortingByDate() {
    std::array<Holiday, 3> holidays = {
        Holiday(Date::create(2026, 12, 25), "Navidad del Señor"),
        Holiday(Date::create(2026, 1, 1), "Año Nuevo"),
        Holiday(Date::create(2026, 7, 28), "Fiestas Patrias"),
    };
    std::sort(holidays.begin(), holidays.end());
    assert(holidays[0].name == "Año Nuevo");
    assert(holidays[1].name == "Fiestas Patrias");
    assert(holidays[2].name == "Navidad del Señor");
}

static void testFullComparisonOrder() {
    const Holiday a = Holiday(Date::create(2026, 1, 1), "A");
    const Holiday b = Holiday(Date::create(2026, 1, 1), "B");
    const Holiday notWorking = a.asNonWorkingDay();
    const Holiday shifted = a.withObserved(Date::create(2026, 1, 2));

    // date first
    assert(Holiday(Date::create(2025, 12, 31), "Z") < a);
    // then name
    assert(a < b);
    // then nonWorking: false sorts before true
    assert(notWorking < a);
    assert(!(a < notWorking));
    // then observed: None sorts before Some
    assert(a < shifted);
    assert(!(shifted < a));

    assert(a == Holiday(Date::create(2026, 1, 1), "A"));
    assert(a != b);
    assert(a <= a);
    assert(a >= a);
}

int main() {
    testConstructorsAndFlags();
    testObservedDateWinsOverStatutoryDate();
    testIsOnOnlyStatutoryDateWithoutObserved();
    testTextOutput();
    testSortingByDate();
    testFullComparisonOrder();

    std::printf("holiday_test: all assertions passed\n");
    return 0;
}
