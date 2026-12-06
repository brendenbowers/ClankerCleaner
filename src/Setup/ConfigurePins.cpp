#include "Setup/ConfigurePins.h"

#include "GPIO/InputPin.h"
#include "GPIO/Pin.h"
#include "Logging/Logging.h"

namespace ClankerCleaner::Setup
{
    namespace
    {
        // Either way Triggered means wet: an NPN sensor pulls the line LOW, a PNP one drives it HIGH.
        void MonitorSensor(GPIO::PinInterface& pins, std::uint32_t pin, Config::SensorOutput output, bool internalPull)
        {
            if(output == Config::SensorOutput::Pnp)
            {
                pins.MonitorPin(GPIO::InputPin(pin, GPIO::Edge::Rising, internalPull ? GPIO::Bias::PullDown : GPIO::Bias::None));
            }
            else
            {
                pins.MonitorPin(GPIO::InputPin(pin, GPIO::Edge::Falling, internalPull ? GPIO::Bias::PullUp : GPIO::Bias::None));
            }
        }
    }

    void ConfigurePins(GPIO::PinInterface& pins, Config::Settings& settings)
    {
        auto gpioLog = Logging::Get("GPIO");

        const bool internalPulls = settings.Gpio.SensorInternalPulls;
        MonitorSensor(pins, settings.Gpio.DirtyTankSensorPin, settings.Gpio.DirtyTankSensorOutput, internalPulls);
        MonitorSensor(pins, settings.Gpio.CleanTankHighSensorPin, settings.Gpio.CleanTankHighSensorOutput, internalPulls);
        MonitorSensor(pins, settings.Gpio.CleanTankLowSensorPin, settings.Gpio.CleanTankLowSensorOutput, internalPulls);
        pins.AddOutputPin(settings.Gpio.PumpRelayPin, settings.Gpio.RelayActiveLow);
        pins.AddOutputPin(settings.Gpio.DirtyTankRinseRelayPin, settings.Gpio.RelayActiveLow);
        pins.AddOutputPin(settings.Gpio.CleanTankFillRelayPin, settings.Gpio.RelayActiveLow);
        pins.AddOutputPin(settings.Gpio.CleanerDosingRelayPin, settings.Gpio.RelayActiveLow);
        pins.Start();

        for (const auto& [id, pin] : pins.GetInputPins())
        {
            gpioLog->info("Monitoring Pin {}", id);
        }

        for (const auto& [id, pin] : pins.GetOutputPins())
        {
            gpioLog->info("Output Pin {}", id);
        }
    }
}
