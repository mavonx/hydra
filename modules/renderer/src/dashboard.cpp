#include <ftxui/ftxui.hpp>
#include <cstddef>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>
#include <ftxui/component/component.hpp>
#include <ftxui/dom/elements.hpp>
#include <ftxui/dom/table.hpp>

#include "hydra/renderer/dashboard.hpp"

using namespace ftxui;

namespace {
    std::string format_count(std::size_t count) {
        auto digits = std::to_string(count);
        for (auto pos = digits.size(); pos > 3; pos -= 3) {
            digits.insert(pos - 3, 1, ',');
        }
        return digits;
    }
}

namespace hydra {
    void render(const Summary& summary) {
        auto screen = ScreenInteractive::FullscreenAlternateScreen();

        std::ostringstream stream;
        stream << std::fixed << std::setprecision(summary.file_size.unit == "B" ? 0 : 2) << summary.file_size.value;
        std::string formatted_size = stream.str();

        const std::string file_info =
            summary.path +
            " - " +
            format_count(summary.rows) +
            " rows " +
            "(" +
            formatted_size +
            " " +
            std::string(summary.file_size.unit) +
            ")";

        std::vector<std::vector<std::string>> table_data;
        table_data.push_back({" # ", "Column"});

        for (size_t i = 0; i < summary.headers.size(); ++i) {
            table_data.push_back({" " + std::to_string(i + 1) + " ", summary.headers[i]});
        }

        auto table = Table(table_data);

        table.SelectAll().Separator(LIGHT);
        table.SelectAll().DecorateCells(center);
        table.SelectAll().Decorate(color(Color::White));

        auto table_element = table.Render();

        auto renderer = Renderer([&] {
            auto top = hbox({
                text(file_info),
                filler(),
            });

            auto bottom = hbox({
                filler(),
                text("Press 'Esc' to exit"),
            });

            return vbox({
                top,
                separatorEmpty(),
                hbox({
                    table_element,
                    filler(),
                }),
                filler(),
                bottom,
            });
        });

        auto component = CatchEvent(renderer, [&](const Event& event) {
            if (event == Event::Escape) {
                screen.Exit();
                return true;
            }

            return false;
        });

        screen.Loop(component);
    }
}
