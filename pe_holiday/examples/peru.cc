// Prints Peru's national holidays for 2022, 2024, 2025 and 2026.
//
// The output is intentionally byte-identical to the Rust reference example:
// the weekday column is padded by UTF-8 code-point count, not by bytes.

#include <cassert>
#include <cstddef>
#include <iostream>
#include <string>
#include <string_view>

#include <klend_ario/holidays/holidays.hh>

namespace {

std::size_t utf8CodePointCount(std::string_view text) {
    std::size_t count = 0;
    for (unsigned char character : text) {
        if ((character & 0xC0) != 0x80) {
            ++count;
        }
    }
    return count;
}

void printWeekday(std::string_view weekday) {
    std::cout << weekday;
    const std::size_t length = utf8CodePointCount(weekday);
    if (length < 9) {
        std::cout << std::string(9 - length, ' ');
    }
}

} // namespace

int main() {
    using klend_ario::holidays::Date;
    using klend_ario::holidays::holidayOn;
    using klend_ario::holidays::holidaysFor;
    using klend_ario::holidays::providerFor;
    using klend_ario::holidays::weekdayNameEs;

    const auto* provider = providerFor("PE");
    assert(provider != nullptr);

    std::cout << provider->displayName() << " (" << provider->countryCode()
              << ") — feriados nacionales, Decreto Legislativo 713\n";
    std::cout << "Source: https://www.gob.pe/feriados\n\n";

    for (int year : {2022, 2024, 2025, 2026}) {
        const auto holidays = holidaysFor("PE", year);
        assert(holidays.has_value());
        std::cout << "=== " << year << " — " << holidays->size()
                  << " feriados ===\n";
        for (const auto& holiday : *holidays) {
            std::cout << holiday.date << "  ";
            printWeekday(weekdayNameEs(holiday.date.weekday()));
            std::cout << "  " << holiday.name << '\n';
        }
        std::cout << '\n';
    }

    // The feriado / día no laborable distinction.
    const Date bridge = Date::create(2026, 7, 27);
    const auto bridgeHoliday = holidayOn("PE", bridge);
    std::cout << "Nota: " << bridge << " (" << weekdayNameEs(bridge.weekday())
              << ") no es feriado (día no laborable del sector público, "
                 "Decreto Supremo 075-2026-PCM): "
              << (bridgeHoliday ? bridgeHoliday->name
                                : std::string_view("no aparece en la base de feriados"))
              << '\n';
    std::cout << "Comprobación: " << Date::create(2026, 7, 28)
              << " es feriado el "
              << weekdayNameEs(Date::create(2026, 7, 28).weekday()) << ".\n";

    return 0;
}
