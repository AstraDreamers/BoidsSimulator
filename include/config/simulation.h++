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

#include <cstdint>
#include <utility>

namespace config::simulation {

    /// **************************************************
    /// ***** Simulation Configurations ******************
    /// **************************************************

    /// @brief Velocity clamp for boids
    /// @note The first value is minimum velocity, the second is the maximum velocity. Both of them shouldn't less than
    /// 0, and maximum velocity cannot be smaller than minimum velocity.
    constexpr inline std::pair<float, float> velocity_clamp{100.F, 500.F};

    static_assert(velocity_clamp.first >= 0.F, "Minimum velocity cannot less than 0!");
    static_assert(velocity_clamp.second >= 0.F, "Maximum velocity cannot less than 0!");
    static_assert(velocity_clamp.first <= velocity_clamp.second,
                  "Minimum velocity must be equal or less than maximum velocity!");

    /// **************************************************
    /// ***** Safety Parameters **************************
    /// **************************************************

    /// @brief Minimum length between 2 objects to ensure safety.
    /// @note This value should NOT become equal or less than ZERO (0.F), or the program will crash due to division of
    /// 0, or simply doesn't work as intended.
    constexpr inline float min_length{0.1F};

    static_assert(min_length > 0.F, "Minimum length between 2 boids cannot equal or less than 0!");

    /// **************************************************
    /// ***** Main Parameters Initialization *************
    /// **************************************************

    /// @brief Initialization of separation gain in objects' behavior.
    constexpr inline float init_gain_separation{0.F};

    /// @brief Initialization of alignment gain in objects' behavior.
    constexpr inline float init_gain_alignment{0.F};

    /// @brief Initialization of cohesion gain in objects' behavior.
    constexpr inline float init_gain_cohesion{0.F};

    /// @brief Initialization of vision range in objects' behavior.
    constexpr inline float init_vision_range{100.F};

    /// @brief Range of separation gain.
    constexpr inline std::pair<float, float> range_gain_separation{0.F, 10.F};

    /// @brief Range of alignment gain.
    constexpr inline std::pair<float, float> range_gain_alignment{0.F, 10.F};

    /// @brief Range of cohesion gain.
    constexpr inline std::pair<float, float> range_gain_cohesion{0.F, 10.F};

    /// @brief Range of vision range.
    constexpr inline std::pair<float, float> range_vision_range{0.F, 100.F};

    /// @brief Initialization of velocity for objects.
    /// @details For example, if the value is 200.F, the velocity for each axis will be randomized from -200.F to 200.F.
    constexpr inline float init_velocity_range{200.F};

    /// @brief Object count in the simulation
    /// @details The object count is constant because the backend uses array, and array requires constant number at
    /// compile time evaluation. We use array to squeeze out performance, as this simulation uses a lot of resources.
    constexpr inline uint32_t init_object_count{200U};

    /// **************************************************
    /// ***** Render Configurations **********************
    /// **************************************************

    /// @brief Point count in the object's shape.
    constexpr inline uint32_t object_render_point_count{5U};

    /// @brief Object radius in rendering.
    constexpr inline float object_render_radius{10.F};

    /// @brief Objects' rotation rate.
    constexpr inline float object_rotation_per_second{10.F};
} // namespace config::simulation
