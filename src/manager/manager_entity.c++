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
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <random>
#include <ranges>

#include "SFML/System/Angle.hpp"
#include "config/simulation.h++"
#include "config/theme.h++"
#include "core/simulation_parameters.h++"
#include "manager/manager_entity.h++"

namespace manager {
    manager_entity::manager_entity(sf::Vector2u window_size, core::simulation_parameters &simulation_parameters) :
        window_size_(window_size), simulation_parameters_(&simulation_parameters) {

        window_size_float_.x = static_cast<float>(window_size_.x);
        window_size_float_.y = static_cast<float>(window_size_.y);

        std::uniform_real_distribution<float> random_x(0.F, static_cast<float>(window_size_.x));
        std::uniform_real_distribution<float> random_y(0.F, static_cast<float>(window_size_.y));
        std::uniform_real_distribution<float> random_v(-config::simulation::init_velocity_range,
                                                       config::simulation::init_velocity_range);

        for (auto &&[pos, vec, acc]: std::views::zip(array_position_, array_velocity_, array_acceleration_)) {
            acc = {0.F, 0.F};
            vec = {random_v(random_engine_), random_v(random_engine_)};
            pos = {random_x(random_engine_), random_y(random_engine_)};
        }

        const float       radius{5.F};
        const std::size_t point{5U};

        circle_shape_.setRadius(radius);
        circle_shape_.setOrigin({radius, radius});
        circle_shape_.setFillColor(config::theme::boids);
        circle_shape_.setPointCount(point);
    }

    manager_entity::~manager_entity() = default;

    auto manager_entity::update(const float time_dt) -> void {
        update_acceleration();
        update_position(time_dt);

        const float rotate{200.F};

        circle_shape_.rotate(sf::degrees(rotate * time_dt));
    }

    auto manager_entity::render(sf::RenderWindow &window) -> void {
        for (const auto &pos: array_position_) {
            circle_shape_.setPosition(pos);
            window.draw(circle_shape_);
        }
    }

    auto manager_entity::update_acceleration() -> void {
        const float vision_range{simulation_parameters_->vision_range};
        const float gain_separation{simulation_parameters_->gain_separation};
        const float gain_alignment{simulation_parameters_->gain_alignment};
        const float gain_cohesion{simulation_parameters_->gain_cohesion};

        for (auto &&[acc1, vel1, pos1]: std::views::zip(array_acceleration_, array_velocity_, array_position_)) {

            uint32_t neighbor_count{0U};
            uint32_t neighbor_count_push{0U};

            sf::Vector2f average_push{0.F, 0.F};
            sf::Vector2f average_velocity{0.F, 0.F};
            sf::Vector2f average_position{0.F, 0.F};

            for (auto &&[acc2, vel2, pos2]: std::views::zip(array_acceleration_, array_velocity_, array_position_)) {
                const float distance{std::hypotf(pos1.x - pos2.x, pos1.y - pos2.y)};

                if (distance <= config::simulation::min_length) {
                    continue;
                }

                if (distance > vision_range) {
                    continue;
                }

                neighbor_count++;

                if (distance <= vision_range) {
                    neighbor_count_push++;

                    const float        interpolation_coefficient{1.F - (distance / vision_range)};
                    const sf::Vector2f difference{pos1.x - pos2.x, pos1.y - pos2.y};
                    const sf::Vector2f difference_normalized{difference / distance};
                    const sf::Vector2f interpolation{difference_normalized * vision_range * interpolation_coefficient};

                    average_push += interpolation;
                }

                average_velocity += vel2;
                average_position += pos2;
            }

            if (neighbor_count_push > 0U) {
                average_push /= static_cast<float>(neighbor_count_push);
                average_push -= vel1;
            }

            if (neighbor_count > 0U) {
                const float neighbor_count_float{static_cast<float>(neighbor_count)};

                average_velocity /= neighbor_count_float;
                average_position /= neighbor_count_float;

                average_velocity -= vel1;
                average_position -= pos1;
                average_position -= vel1;
            }

            acc1 = (gain_separation * average_push) + (gain_alignment * average_velocity) +
                   (gain_cohesion * average_position);
        }
    }

    auto manager_entity::update_position(const float time_dt) -> void {
        /// Update velocity
        for (auto &&[acc, vel]: std::views::zip(array_acceleration_, array_velocity_)) {
            vel += acc * time_dt;
        }

        /// Clamp velocity into min/max value

        for (auto &vel: array_velocity_) {
            const float length{std::hypotf(vel.x, vel.y)};

            if (length <= 0.F) {
                continue;
            }

            if (length < config::simulation::velocity_clamp.first) {
                vel *= config::simulation::velocity_clamp.first / length;
            }

            if (length > config::simulation::velocity_clamp.second) {
                vel *= config::simulation::velocity_clamp.second / length;
            }
        }

        /// Update position
        for (auto &&[vel, pos]: std::views::zip(array_velocity_, array_position_)) {
            pos += vel * time_dt;
        }

        /// Wrap position
        for (auto &pos: array_position_) {
            pos = wrap_position(pos, window_size_float_);
        }

        /// Reset acceleration
        for (auto &acc: array_acceleration_) {
            acc = {0.F, 0.F};
        }
    }
} // namespace manager
