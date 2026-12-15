# NUMEN One

An embedded AI-assisted calculator project, combining conventional graphing calculator functionality with an ESP32-based controller and wireless connectivity.

## Project overview

NUMEN One explores the integration of AI capabilities into existing graphing calculator platforms through a modular hardware and software architecture.

The project is currently in the prototype development phase, focusing on hardware validation and calculator communication.

## Technical specifications

| Parameter | Specification |
|---|---|
| Project | NUMEN |
| Product | NUMEN One |
| Prototype platform | TI-82 |
| Release target | TI-84 Plus |
| Prototype controller | ESP32-S3 Mini |
| Flash | 4 MiB |
| PSRAM | 2 MiB |
| Programming language | C++ |
| Framework | Arduino |
| Development environment | PlatformIO |
| IDE | Visual Studio Code |
| Wireless communication | 2.4 GHz Wi-Fi |
| Calculator communication | TI-Link — pending validation |
| AI provider | TBD |
| Power supply | TBD |

## Development status

**Current prototype:** P01  
**Current phase:** Electrical interface validation  
**Last updated:** 2026-12-15

### Hardware
- [x] HW-01 — Prototype controller selection
- [ ] HW-02 — TI-82 electrical interface validation
- [ ] Hardware integration
- [ ] Power supply development
- [ ] Custom PCB development

### Firmware
- [x] FW-01 — Development environment validation
- [x] FW-02 — ESP32 standalone hardware validation
- [ ] FW-03 — TI-82 communication
- [ ] AI integration
- [ ] User interface integration
- [ ] System-level firmware validation

## Prototype validation

The ESP32-S3 prototype controller has been approved for continued development.

| Test | Result |
|---|---|
| Firmware compilation and upload | PASS |
| Native USB serial | PASS |
| GPIO output | PASS — 3.33 V / 0.00 V |
| GPIO input and pull-up | PASS |
| Wi-Fi scanning | PASS |
| Wi-Fi connectivity | PASS |
| PSRAM allocation and verification | PASS |
| Hardware reset | PASS |
| USB power-cycle recovery | PASS |
| 60-minute runtime stability | PASS |

### Runtime test results

| Parameter | Result |
|---|---|
| Test duration | 60 minutes |
| PSRAM memory tests | 360 |
| Memory errors | 0 |
| Wi-Fi disconnections | 0 |
| Final free heap | 278,724 bytes |
| Final free PSRAM | 994,288 bytes |
| Final RSSI | −66 dBm |

## Known issues and open items

- Slow initial Wi-Fi connection.
- Independent cold-boot behavior requires further verification.
- Original USB host instability root cause remains unknown.
- Exact ESP32-S3 board model remains unverified.
- Complete heap history and independent GPIO measurements during combined testing are unavailable.
- TI-82 electrical interface requires validation before physical integration.

## Development principles

- Modular hardware and software architecture.
- Incremental development and validation.
- Functionality before optimization.
- Provider-independent AI integration.
- Separation of hardware communication and application logic.
- Secure handling of API credentials.
- Clearly identifiable AI functionality for legitimate educational use.

## Naming conventions

| Item | Convention |
|---|---|
| Project | NUMEN |
| Product | NUMEN One |
| Repository | numen-one |
| Hardware revisions | Rev A, Rev B, Rev C |
| Firmware versions | v0.1.0, v0.2.0, v1.0.0 |
| Prototypes | P01, P02, P03 |

## Version control

- `main` — Stable development milestones.
- `develop` — Active development.
- API keys, credentials and local secrets must never be committed.

## Current milestone

Establish reliable bidirectional communication between the ESP32-S3 and TI-82.

**Next step:** HW-02 — TI-82 electrical interface validation.

**Dependency:** HW-02 must be completed before physical integration for FW-03.

## License

Not yet determined.

---

NUMEN One — Under active development.
