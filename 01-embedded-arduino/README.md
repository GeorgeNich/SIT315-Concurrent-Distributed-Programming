# Embedded / Interrupt-Driven Programming

Arduino (C++) programs written for the TinkerCad simulator, progressing from
simple polling to efficient interrupt-driven designs.

- **01-sense-think-act** — a basic sense→think→act loop reading a motion sensor
- **02-interrupt-driven** — the same behaviour rewritten to use hardware
  interrupts instead of polling, so the board reacts on the event rather than
  wasting cycles checking
- **03-multiple-inputs** — handling multiple interrupt sources on one board
- **04-timer-based-interrupts** — adding timer-based interrupts alongside
  external ones

The progression is the point: each version does the same job more efficiently
by moving from polling to an event-driven interrupt model.
