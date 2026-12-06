/*

BoidsSimulator - A simple flocking simulation.
Copyright (C) 2026  AstraDreamers

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <https://www.gnu.org/licenses/>.

*/

#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System/Vector2.hpp>
#include <SFML/Window/Mouse.hpp>
#include <cstddef>
#include <format>
#include <memory>
#include <stdexcept>
#include <string>

#include "SFML/Graphics/Text.hpp"
#include "cmrc.h++"
#include "cmrc/cmrc.hpp"
#include "config/simulation.h++"
#include "config/theme.h++"
#include "config/ui.h++"
#include "core/simulation_parameters.h++"
#include "manager/manager_ui.h++"
#include "manager/ui/slider.h++"

namespace manager {
    manager_ui::manager_ui(const sf::Vector2u window_size, core::simulation_parameters &simulation_parameters) :
        window_size_(window_size), simulation_parameters_(&simulation_parameters) {

        /// ****************************
        /// ***** Font loading *********
        /// ****************************

        const cmrc::embedded_filesystem embedded_filesystem{cmrc::assets::get_filesystem()};
        const std::string               embedded_font_path{"assets/fonts/google_sans.ttf"};

        if (!embedded_filesystem.exists(embedded_font_path)) {
            throw std::runtime_error("Can't open file " + embedded_font_path);
        }

        if (const cmrc::file font{embedded_filesystem.open(embedded_font_path)};
            !font_.openFromMemory(font.begin(), font.size())) {
            throw std::runtime_error("Can't open stream " + embedded_font_path);
        }

        /// ****************************
        /// ***** Text *****************
        /// ****************************
        text_title_ = std::make_unique<sf::Text>(font_);
        text_title_->setString("Boids Algorithm");
        text_title_->setCharacterSize(config::ui::size_text_title);
        text_title_->setPosition(config::ui::position_text_title);
        text_title_->setOrigin(text_title_->getLocalBounds().position);
        text_title_->setFillColor(config::theme::text_title);

        text_fps_ = std::make_unique<sf::Text>(font_);
        text_fps_->setCharacterSize(config::ui::size_text_fps);
        text_fps_->setPosition({static_cast<float>(window_size_.x) - static_cast<float>(config::ui::size_text_fps),
                                static_cast<float>(config::ui::size_text_fps)});


        const float slider_count_float{4.F};

        for (std::size_t i{0UL}; i < 4UL; i++) {
            text_slider_name_.at(i) = std::make_unique<sf::Text>(font_);
            text_slider_name_.at(i)->setCharacterSize(config::ui::size_text_slider_name);
            text_slider_name_.at(i)->setPosition(
                    {((static_cast<float>(i) / slider_count_float) * static_cast<float>(window_size_.x)) +
                             (0.05F * static_cast<float>(window_size_.x)),
                     0.85F * static_cast<float>(window_size_.y)});
            text_slider_name_.at(i)->setOrigin(text_slider_name_.at(i)->getLocalBounds().position);
            text_slider_name_.at(i)->setFillColor(config::theme::text_slider_name);
            text_slider_name_.at(i)->setString(slider_names.at(i));

            text_slider_value_.at(i) = std::make_unique<sf::Text>(font_);
            text_slider_value_.at(i)->setCharacterSize(config::ui::size_text_slider_value);
            text_slider_value_.at(i)->setPosition({text_slider_name_.at(i)->getPosition().x +
                                                           text_slider_name_.at(i)->getGlobalBounds().size.x +
                                                           config::ui::size_space_between_slider_name_and_value,
                                                   text_slider_name_.at(i)->getPosition().y});
            text_slider_value_.at(i)->setOrigin(text_slider_name_.at(i)->getLocalBounds().position);
            text_slider_value_.at(i)->setFillColor(config::theme::text_slider_value);
        }

        /// ****************************
        /// ***** Slider ***************
        /// ****************************

        slider_.at(0UL) = std::make_unique<ui::slider>(simulation_parameters_->gain_separation,
                                                       config::simulation::range_gain_separation);
        slider_.at(1UL) = std::make_unique<ui::slider>(simulation_parameters_->gain_alignment,
                                                       config::simulation::range_gain_alignment);
        slider_.at(2UL) = std::make_unique<ui::slider>(simulation_parameters_->gain_cohesion,
                                                       config::simulation::range_gain_cohesion);
        slider_.at(3UL) = std::make_unique<ui::slider>(simulation_parameters_->vision_range,
                                                       config::simulation::range_vision_range);

        for (std::size_t i{0UL}; i < 4UL; i++) {
            slider_.at(i)->set_position(
                    {((static_cast<float>(i) / slider_count_float) * static_cast<float>(window_size_.x)) +
                             (0.05f * static_cast<float>(window_size_.x)),
                     config::ui::position_slider_main_y_scale * static_cast<float>(window_size_.y)});
            slider_.at(i)->set_size({0.15f * static_cast<float>(window_size_.x), config::ui::size_sliders});

            slider_.at(i)->set_color_background(config::theme::slider_background);
            slider_.at(i)->set_color_active(config::theme::slider_active);
            slider_.at(i)->set_color_inactive(config::theme::slider_inactive);
        }
    }

    manager_ui::~manager_ui() = default;

    auto manager_ui::update(float const time_dt) -> void {
        const sf::Vector2f mouse_position{sf::Mouse::getPosition()};
        const bool         mouse_clicked{sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)};

        for (const auto &slider: slider_) {
            slider->update(time_dt, mouse_position, mouse_clicked);
        }

        text_slider_value_.at(0UL)->setString(std::format("{:.2f}", simulation_parameters_->gain_separation));
        text_slider_value_.at(1UL)->setString(std::format("{:.2f}", simulation_parameters_->gain_alignment));
        text_slider_value_.at(2UL)->setString(std::format("{:.2f}", simulation_parameters_->gain_cohesion));
        text_slider_value_.at(3UL)->setString(std::format("{:.2f}", simulation_parameters_->vision_range));

        fps_clock_ += time_dt;
        fps_count_++;

        if (fps_clock_ >= 1.F) {
            text_fps_->setString(std::format("FPS: {}", fps_count_));
            text_fps_->setOrigin(text_fps_->getLocalBounds().position +
                                 sf::Vector2f(text_fps_->getLocalBounds().size.x, 0.F));

            fps_clock_ = 0.F;
            fps_count_ = 0U;
        }
    }

    auto manager_ui::render(sf::RenderWindow &window) const -> void {
        window.draw(*text_title_);
        window.draw(*text_fps_);

        for (std::size_t i{0UL}; i < 4UL; i++) {
            slider_.at(i)->render(window);
            window.draw(*text_slider_name_.at(i));
            window.draw(*text_slider_value_.at(i));
        }
    }
} // namespace manager
