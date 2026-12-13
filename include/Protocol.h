#pragma once
#include <Arduino.h>
struct Pulse { uint32_t durationUs; bool level; };
class Protocol {
public:
 virtual ~Protocol() = default;
 virtual const char* name() const = 0;
 virtual void observe(const Pulse& pulse) = 0;
 virtual bool validated() const = 0;
};
