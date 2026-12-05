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

#pragma once

#include <SFML/Graphics/PrimitiveType.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/VertexArray.hpp>
#include <SFML/System/Vector2.hpp>
#include <array>
#include <cmath>
#include <random>

#include "../config/simulation.h++"
#include "../core/simulation_parameters.h++"

namespace manager {

    /// @brief Managing the entities in the simulation.
    class manager_entity {
    public:
        /// @brief Construct a new manager_entity object.
        /// @param window_size The size of the window.
        /// @param simulation_parameters The simulation parameters.
        manager_entity(sf::Vector2u window_size, core::simulation_parameters &simulation_parameters);
        ~manager_entity();

        manager_entity(const manager_entity &)                         = delete;
        auto operator=(const manager_entity &) -> manager_entity &     = delete;
        manager_entity(manager_entity &&) noexcept                     = delete;
        auto operator=(manager_entity &&) noexcept -> manager_entity & = delete;

        /// @brief Update the simulation.
        /// @param time_dt The delta time since the last update.
        auto update(float time_dt) -> void;

        /// @brief Render the simulation.
        /// @param window The window to render to.
        auto render(sf::RenderWindow &window) -> void;

    private:
        auto update_acceleration() -> void;
        auto update_position(float time_dt) -> void;

        [[nodiscard]] static auto wrap_position(sf::Vector2f position, sf::Vector2f max_bounds) noexcept
                -> sf::Vector2f {
            return position - sf::Vector2f(max_bounds.x * std::floor(position.x / max_bounds.x),
                                           max_bounds.y * std::floor(position.y / max_bounds.y));
        }

        sf::Vector2u                 window_size_{0U, 0U};
        sf::Vector2f                 window_size_float_{0.F, 0.F};
        core::simulation_parameters *simulation_parameters_{nullptr};

        sf::VertexArray render_array_{sf::PrimitiveType::Points, config::simulation::init_object_count};


        std::array<sf::Vector2f, config::simulation::init_object_count> array_position_{};
        std::array<sf::Vector2f, config::simulation::init_object_count> array_velocity_{};
        std::array<sf::Vector2f, config::simulation::init_object_count> array_acceleration_{};

        std::random_device                    random_device_;
        std::mt19937_64                       random_engine_{random_device_()};
        std::uniform_real_distribution<float> random_inconsistency_{-100.F, 100.F};
    };
} // namespace manager
