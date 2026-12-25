#undef NDEBUG

#include <cassert>
#include <cstddef>
#include <cstdio>
#include <functional>
#include <string_view>
#include <vector>

#include <klend_ario/holidays/date.hh>
#include <klend_ario/holidays/holiday.hh>
#include <klend_ario/holidays/provider.hh>
#include <klend_ario/holidays/registry.hh>

using klend_ario::holidays::Date;
using klend_ario::holidays::Holiday;
using klend_ario::holidays::HolidayProvider;
using klend_ario::holidays::RegistryError;
using klend_ario::holidays::Weekday;
using klend_ario::holidays::holidayOn;
using klend_ario::holidays::holidaysFor;
using klend_ario::holidays::init;
using klend_ario::holidays::isHoliday;
using klend_ario::holidays::providerFor;
using klend_ario::holidays::registerProvider;
using klend_ario::holidays::registeredCountries;

namespace {

// Placeholder provider used to prove the extension point works.
//
// This is not the real Chilean holiday table: it exists only so the tests can
// exercise registration, lookup and the observed field.
class DemoChile final : public HolidayProvider {
  public:
    std::string_view countryCode() const noexcept override { return "CL"; }
    std::string_view displayName() const noexcept override {
        return "Chile (demo placeholder)";
    }

    void forEachHoliday(
        int year, const std::function<void(const Holiday&)>& visit) const override {
        const auto newYear = Date::fromYmd(year, 1, 1);
        if (newYear) {
            visit(Holiday(*newYear, "Año Nuevo"));
        }
        const auto christmas = Date::fromYmd(year, 12, 25);
        if (christmas) {
            visit(Holiday(*christmas, "Navidad"));
        }
        const auto shifted = Date::fromYmd(year, 6, 29);
        if (shifted) {
            int offset = 0;
            switch (shifted->weekday()) {
                case Weekday::Monday:
                    offset = 0;
                    break;
                case Weekday::Tuesday:
                    offset = 6;
                    break;
                case Weekday::Wednesday:
                    offset = 5;
                    break;
                case Weekday::Thursday:
                    offset = 4;
                    break;
                case Weekday::Friday:
                    offset = 3;
                    break;
                case Weekday::Saturday:
                    offset = 2;
                    break;
                case Weekday::Sunday:
                    offset = 1;
                    break;
            }
            visit(Holiday(*shifted, "San Pedro y San Pablo")
                      .withObserved(shifted->addDays(offset)));
        }
    }
};

class BrokenProvider final : public HolidayProvider {
  public:
    std::string_view countryCode() const noexcept override { return "PERU"; }
    void forEachHoliday(
        int, const std::function<void(const Holiday&)>&) const override {}
};

const DemoChile kDemoChile;
const BrokenProvider kBroken;

bool containsCountry(const std::vector<std::string_view>& countries,
                     std::string_view code) {
    for (std::string_view country : countries) {
        if (country == code) {
            return true;
        }
    }
    return false;
}

void testANewCountryCanBeRegisteredAndQueried() {
    assert(providerFor("CL") == nullptr);

    assert(!registerProvider(kDemoChile).has_value());

    const HolidayProvider* provider = providerFor("cl");
    assert(provider != nullptr);
    assert(provider->countryCode() == "CL");
    assert(containsCountry(registeredCountries(), "CL"));

    const auto holidays = holidaysFor("CL", 2026);
    assert(holidays.has_value());
    assert(holidays->size() == 3);
    assert((*holidays)[0].date == Date::create(2026, 1, 1));
    assert((*holidays)[2].name == "San Pedro y San Pablo");

    // 2026-06-29 is a Monday: no shift (the observed date is the same day).
    assert((*holidays)[2].observed.has_value());
    assert(*(*holidays)[2].observed == Date::create(2026, 6, 29));
    const auto onMonday = isHoliday("CL", Date::create(2026, 6, 29));
    assert(onMonday.has_value() && *onMonday);
}

void testObservedDatesAreReportedByIsHolidayAndHolidayOn() {
    // 2027-06-29 is a Tuesday, so the demo provider shifts it to Monday
    // 2027-07-05.
    const auto holidays = holidaysFor("CL", 2027);
    assert(holidays.has_value());

    const Holiday* shifted = nullptr;
    for (const Holiday& holiday : *holidays) {
        if (holiday.name == "San Pedro y San Pablo") {
            shifted = &holiday;
        }
    }
    assert(shifted != nullptr);
    assert(shifted->date == Date::create(2027, 6, 29));
    assert(shifted->observed.has_value());
    assert(*shifted->observed == Date::create(2027, 7, 5));
    assert(shifted->effectiveDate() == Date::create(2027, 7, 5));

    const auto observedDay = isHoliday("CL", Date::create(2027, 7, 5));
    const auto statutoryDay = isHoliday("CL", Date::create(2027, 6, 29));
    assert(observedDay.has_value() && *observedDay);
    assert(statutoryDay.has_value() && *statutoryDay);

    const auto onObserved = holidayOn("CL", Date::create(2027, 7, 5));
    assert(onObserved.has_value());
    assert(onObserved->name == "San Pedro y San Pablo");
}

void testInvalidCountryCodesAreReported() {
    const auto error = registerProvider(kBroken);
    assert(error.has_value());
    assert(error->code == RegistryError::Code::InvalidCountryCode);
    assert(error->countryCode == "PERU");
    assert(providerFor("PERU") == nullptr);
}

// MUST run last: it replaces the built-in PE provider for the rest of this
// process.
void testAConsumerCanOverrideTheBuiltinProvider() {
    const auto builtin = holidaysFor("PE", 2026);
    assert(builtin.has_value());
    assert(builtin->size() == 16);

    struct PeruOverride final : HolidayProvider {
        std::string_view countryCode() const noexcept override { return "PE"; }
        std::string_view displayName() const noexcept override {
            return "Perú (override)";
        }
        void forEachHoliday(
            int year,
            const std::function<void(const Holiday&)>& visit) const override {
            const auto date = Date::fromYmd(year, 7, 28);
            if (date) {
                visit(Holiday(*date, "Solo Fiestas Patrias"));
            }
        }
    };
    static const PeruOverride kPeruOverride;

    assert(!registerProvider(kPeruOverride).has_value());

    const auto overridden = holidaysFor("PE", 2026);
    assert(overridden.has_value());
    assert(overridden->size() == 1);
    assert((*overridden)[0].name == "Solo Fiestas Patrias");

    // ...and the override survives re-initialisation.
    init();
    const auto afterInit = holidaysFor("PE", 2026);
    assert(afterInit.has_value());
    assert(afterInit->size() == 1);
}

} // namespace

int main() {
    testANewCountryCanBeRegisteredAndQueried();
    testObservedDatesAreReportedByIsHolidayAndHolidayOn();
    testInvalidCountryCodesAreReported();
    testAConsumerCanOverrideTheBuiltinProvider();

    std::printf("custom_provider_test: all assertions passed\n");
    return 0;
}
