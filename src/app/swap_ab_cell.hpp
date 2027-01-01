#pragma once

#include "settings.hpp"

#include <borealis.hpp>
#include <functional>

namespace ounce
{

// Settings and the quick menu edit the same preference. Only the quick
// menu has a live controller to update.
inline brls::BooleanCell* swapABCell(const std::function<void(bool)>& apply = {})
{
    auto* cell = new brls::BooleanCell();
    cell->init("Swap A/B", settings().swapAB, [apply](bool on) {
        settings().swapAB = on;
        if (apply)
            apply(on);
        if (!settings().save())
            brls::Application::notify("The A/B setting changed but could not be saved.");
    });
    return cell;
}

}
