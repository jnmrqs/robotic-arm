/*!
 * @file stop_signal.hpp
 * @brief Source of emergency stop requests, polled while the arm is moving.
 */
#ifndef INC_CORE_MOVEMENT_STOP_SIGNAL_HPP
#define INC_CORE_MOVEMENT_STOP_SIGNAL_HPP

namespace core::movement
{
    class stop_signal
    {
      public:
        [[nodiscard]] virtual bool is_stop_requested( ) = 0;

      protected:
        ~stop_signal( ) = default;
    };
} // namespace core::movement

#endif // !INC_CORE_MOVEMENT_STOP_SIGNAL_HPP