#undef NDEBUG

#include <algorithm>
#include <cassert>
#include <condition_variable>
#include <cstddef>
#include <cstdio>
#include <functional>
#include <mutex>
#include <string_view>
#include <thread>
#include <vector>

#include <klend_ario/holidays/date.hh>
#include <klend_ario/holidays/holiday.hh>
#include <klend_ario/holidays/provider.hh>
#include <klend_ario/holidays/registry.hh>

using klend_ario::holidays::Date;
using klend_ario::holidays::Holiday;
using klend_ario::holidays::HolidayProvider;
using klend_ario::holidays::RegistryError;
using klend_ario::holidays::holidayOn;
using klend_ario::holidays::holidaysFor;
using klend_ario::holidays::init;
using klend_ario::holidays::isHoliday;
using klend_ario::holidays::providerFor;
using klend_ario::holidays::providers;
using klend_ario::holidays::registerProvider;
using klend_ario::holidays::registeredCountries;

namespace {

struct Entry {
    unsigned month;
    unsigned day;
    std::string_view name;
};

// Minimal provider with fixed month/day entries. Deliberately declared
// static/global: the registry stores a non-owning pointer.
class FixedProvider final : public HolidayProvider {
  public:
    FixedProvider(std::string_view code, std::string_view display,
                  const Entry* entries, std::size_t count)
        : code_(code), display_(display), entries_(entries), count_(count) {}

    std::string_view countryCode() const noexcept override { return code_; }
    std::string_view displayName() const noexcept override { return display_; }

    void forEachHoliday(
        int year, const std::function<void(const Holiday&)>& visit) const override {
        for (std::size_t index = 0; index < count_; ++index) {
            const auto date =
                Date::fromYmd(year, entries_[index].month, entries_[index].day);
            if (date) {
                visit(Holiday(*date, entries_[index].name));
            }
        }
    }

  private:
    std::string_view code_;
    std::string_view display_;
    const Entry* entries_;
    std::size_t count_;
};

constexpr Entry kXaEntries[] = {{1, 1, "New Year"}, {12, 25, "Christmas"}};
constexpr Entry kXbEntries[] = {{12, 25, "Christmas"}};
constexpr Entry kXdEntries[] = {{12, 25, "Christmas"}};
constexpr Entry kXeEntries[] = {{1, 1, "New Year"}};
constexpr Entry kXqEntries[] = {{1, 1, "New Year"}};
constexpr Entry kXqReplacementEntries[] = {{6, 1, "Replacement Day"}};
constexpr Entry kPeOverrideEntries[] = {{7, 28, "Solo Fiestas Patrias"}};
constexpr Entry kNoEntries[] = {{0, 0, ""}};

const FixedProvider kXA{"XA", "XA", kXaEntries, 2};
const FixedProvider kXB{"XB", "XB", kXbEntries, 1};
const FixedProvider kXD{"XD", "XD", kXdEntries, 1};
const FixedProvider kXE{"XE", "XE", kXeEntries, 1};
const FixedProvider kXQ{"XQ", "XQ", kXqEntries, 1};
const FixedProvider kXQReplacement{"XQ", "XQ", kXqReplacementEntries, 1};
const FixedProvider kPeOverride{"PE", "Perú (override)", kPeOverrideEntries, 1};
const FixedProvider kBad{"PERU", "PERU", kNoEntries, 0};

bool isValidCountryCode(std::string_view code) {
    if (code.size() != 2) {
        return false;
    }
    for (char character : code) {
        const bool letter = (character >= 'A' && character <= 'Z') ||
                            (character >= 'a' && character <= 'z');
        if (!letter) {
            return false;
        }
    }
    return true;
}

// MUST run first: it exercises the lazy built-in insertion path before any
// other test has forced the built-ins to load.
void testBuiltinsNeverClobberAConsumerProviderRegisteredFirst() {
    assert(!registerProvider(kPeOverride).has_value());

    const HolidayProvider* provider = providerFor("PE");
    assert(provider != nullptr);
    assert(provider->displayName() == "Perú (override)");
    const std::vector<Holiday> holidays = provider->holidaysForYear(2026);
    assert(holidays.size() == 1);
    assert(holidays[0].name == "Solo Fiestas Patrias");

    init();
    provider = providerFor("PE");
    assert(provider != nullptr);
    assert(provider->displayName() == "Perú (override)");
    assert(provider->holidaysForYear(2026).size() == 1);

    std::size_t peCount = 0;
    for (const HolidayProvider* registered : providers()) {
        if (registered->countryCode() == "PE") {
            ++peCount;
        }
    }
    assert(peCount == 1);
}

void testTraitDefaultsBuildSortedListsAndAnswerQueries() {
    assert(!registerProvider(kXA).has_value());

    const HolidayProvider* provider = providerFor("XA");
    assert(provider != nullptr);
    assert(provider->displayName() == "XA");

    const std::vector<Holiday> holidays = provider->holidaysForYear(2026);
    assert(holidays.size() == 2);
    assert(holidays[0].date == Date::create(2026, 1, 1));
    assert(holidays[1].date == Date::create(2026, 12, 25));

    assert(provider->isHoliday(Date::create(2026, 1, 1)));
    assert(!provider->isHoliday(Date::create(2026, 1, 2)));

    const auto christmas = provider->holidayOn(Date::create(2026, 12, 25));
    assert(christmas.has_value());
    assert(christmas->name == "Christmas");
    assert(!provider->holidayOn(Date::create(2026, 12, 24)).has_value());
}

void testAllocatingAndVisitorPathsAgree() {
    assert(!registerProvider(kXB).has_value());
    const HolidayProvider* provider = providerFor("XB");
    assert(provider != nullptr);

    std::vector<Holiday> visited;
    provider->forEachHoliday(2025, [&visited](const Holiday& holiday) {
        visited.push_back(holiday);
    });
    assert(visited == provider->holidaysForYear(2025));
}

void testLookupIsCaseInsensitiveAndTrims() {
    assert(!registerProvider(kXE).has_value());
    assert(providerFor("XE") != nullptr);
    assert(providerFor("xe") != nullptr);
    assert(providerFor(" xe ") != nullptr);
    assert(providerFor("X") == nullptr);
    assert(providerFor("XY") == nullptr);
    assert(providerFor("") == nullptr);
    assert(providerFor("ÑÑ") == nullptr);
}

void testRegisteringTheSameCodeReplacesTheProvider() {
    assert(!registerProvider(kXQ).has_value());
    auto holidays = holidaysFor("XQ", 2026);
    assert(holidays.has_value());
    assert(holidays->size() == 1);
    assert((*holidays)[0].name == "New Year");

    assert(!registerProvider(kXQReplacement).has_value());
    holidays = holidaysFor("XQ", 2026);
    assert(holidays.has_value());
    assert(holidays->size() == 1);
    assert((*holidays)[0].name == "Replacement Day");
}

void testInvalidCountryCodesAreRejected() {
    const auto error = registerProvider(kBad);
    assert(error.has_value());
    assert(error->code == RegistryError::Code::InvalidCountryCode);
    assert(error->countryCode == "PERU");
    assert(error->toString() ==
           "invalid country code \"PERU\": expected two ASCII letters, e.g. \"PE\"");
    assert(providerFor("PERU") == nullptr);
}

void testInitIsIdempotentAndListsCountries() {
    init();
    init();
    const std::vector<std::string_view> first = registeredCountries();
    init();
    const std::vector<std::string_view> second = registeredCountries();
    assert(first.size() == second.size());
    assert(std::equal(first.begin(), first.end(), second.begin()));

    for (std::string_view code : second) {
        assert(isValidCountryCode(code));
    }

    // No duplicate country codes.
    std::vector<std::string_view> sorted = second;
    std::sort(sorted.begin(), sorted.end());
    const auto uniqueEnd = std::unique(sorted.begin(), sorted.end());
    assert(static_cast<std::size_t>(uniqueEnd - sorted.begin()) == sorted.size());
}

void testConvenienceWrappersReportUnknownCountries() {
    assert(!holidaysFor("XY", 2026).has_value());
    assert(!isHoliday("XY", Date::create(2026, 1, 1)).has_value());
    assert(!holidayOn("XY", Date::create(2026, 1, 1)).has_value());
}

void testRegistrySurvivesConcurrentAccess() {
    std::mutex gateMutex;
    std::condition_variable gate;
    int waiting = 0;
    bool go = false;

    std::vector<std::thread> threads;
    threads.reserve(8);
    for (int worker = 0; worker < 8; ++worker) {
        threads.emplace_back([&, worker]() {
            {
                std::unique_lock<std::mutex> lock(gateMutex);
                ++waiting;
                gate.notify_all();
                gate.wait(lock, [&go]() { return go; });
            }

            for (int iteration = 0; iteration < 250; ++iteration) {
                assert(!registerProvider(kXD).has_value());
                assert(providerFor("XD") != nullptr);
                assert(holidaysFor("xd", 2000 + worker).has_value());
                if (iteration % 50 == 0) {
                    init();
                }
            }
        });
    }

    {
        std::unique_lock<std::mutex> lock(gateMutex);
        gate.wait(lock, [&waiting]() { return waiting == 8; });
        go = true;
    }
    gate.notify_all();

    for (std::thread& thread : threads) {
        thread.join();
    }
}

} // namespace

int main() {
    testBuiltinsNeverClobberAConsumerProviderRegisteredFirst();
    testTraitDefaultsBuildSortedListsAndAnswerQueries();
    testAllocatingAndVisitorPathsAgree();
    testLookupIsCaseInsensitiveAndTrims();
    testRegisteringTheSameCodeReplacesTheProvider();
    testInvalidCountryCodesAreRejected();
    testInitIsIdempotentAndListsCountries();
    testConvenienceWrappersReportUnknownCountries();
    testRegistrySurvivesConcurrentAccess();

    std::printf("registry_test: all assertions passed\n");
    return 0;
}
