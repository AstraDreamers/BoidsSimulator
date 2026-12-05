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
#include <random>
#include <ranges>

#include "config/simulation.h++"
#include "config/theme.h++"
#include "core/simulation_parameters.h++"
#include "manager/manager_entity.h++"

namespace manager {
    manager_entity::manager_entity(sf::Vector2u window_size, core::simulation_parameters &simulation_parameters) :
        window_size_(window_size), simulation_parameters_(&simulation_parameters) {

        window_size_float_.x = static_cast<float>(window_size_.x);
        window_size_float_.y = static_cast<float>(window_size_.y);

        std::random_device random_device;
        std::mt19937_64    random_engine{random_device()};

        std::uniform_real_distribution<float> random_x(0.F, static_cast<float>(window_size_.x));
        std::uniform_real_distribution<float> random_y(0.F, static_cast<float>(window_size_.y));
        std::uniform_real_distribution<float> random_v(-config::simulation::init_velocity_range,
                                                       config::simulation::init_velocity_range);

        for (auto &&[pos, vec, acc]: std::views::zip(array_position_, array_velocity_, array_position_)) {
            acc = {0.F, 0.F};
            vec = {random_v(random_engine), random_v(random_engine)};
            pos = {random_x(random_engine), random_y(random_engine)};
        }

        for (auto &indices: render_array_) {
            indices.color = config::theme::boids;
        }
    }

    manager_entity::~manager_entity() = default;

    auto manager_entity::update(const float time_dt) -> void {
        update_acceleration(time_dt);
        update_position(time_dt);
    }

    auto manager_entity::render(sf::RenderWindow &window) -> void { window.draw(render_array_); }

    auto manager_entity::update_acceleration(const float time_dt) -> void {
        const float vision_range_square{simulation_parameters_->vision_range * simulation_parameters_->vision_range};
        const float gain_separation{simulation_parameters_->gain_separation};
        const float gain_alignment{simulation_parameters_->gain_alignment};
        const float gain_cohesion{simulation_parameters_->gain_cohesion};
    }

    auto manager_entity::update_position(const float time_dt) -> void {
        /// Update velocity
        for (auto &&[acc, vec]: std::views::zip(array_acceleration_, array_velocity_)) {
            vec += acc * time_dt;
        }

        /// Update position
        for (auto &&[vec, pos]: std::views::zip(array_velocity_, array_position_)) {
            pos += vec * time_dt;
        }

        /// Wrap position
        for (auto &pos: array_position_) {
            pos = wrap_position(pos, window_size_float_);
        }

        /// Reset acceleration
        for (auto &acc: array_acceleration_) {
            acc = {0.F, 0.F};
        }

        /// Copy the position into indicies
        for (auto &&[indicies, pos]: std::views::zip(render_array_, array_position_)) {
            indicies.position = pos;
        }
    }
} // namespace manager
