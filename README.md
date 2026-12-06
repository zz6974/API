# API

A C++17 camera management server with HTTP, TCP, UDP, WebSocket, WebRTC, and a Qt-based interface. It provides device registration, camera discovery, live frame delivery, remote photo capture, and photo storage.

## Features

- Camera login and device ID allocation
- TCP camera connections and command delivery
- UDP heartbeat/online status tracking
- HTTP API for cameras and photos
- WebSocket live frame streaming
- Remote photo capture and JPEG storage
- WebRTC session support
- Qt UI components and OpenCV integration
- Modular source layout for common, domain, application, web, and infrastructure code

## Architecture

- `include/api/common` — shared types and configuration
- `include/api/domain` — domain models and protocol constants
- `include/api/app` — application services and interfaces
- `include/api/web` — HTTP routes and controllers
- `include/api/infra` — network, storage, and ID allocation implementations
- `src/api/` — corresponding implementations
- `src/main.cpp` — executable entry point
- `src/api/AppContext.cpp` — dependency composition and service lifecycle
- `CC_SDK/` — bundled C/C++ SDK dependencies
- `www/` — web assets
- `docs/` — project documentation

## Requirements

- C++17-compatible compiler
- CMake 4.2 or newer
- Qt 6 Widgets
- OpenCV
- A platform supported by the bundled SDK dependencies

Additional dependencies are managed through the CMake configuration and bundled `CC_SDK`/`Environment` directories.

## Build

Configure and build the `API` executable:

```bash
cmake -S . -B build
cmake --build build --target API -j
```

The Qt MinGW prefix is detected automatically when present in the standard D:/Qt/6.8.3/mingw_64 location. Set `CMAKE_PREFIX_PATH` manually if Qt is installed elsewhere.

## Configuration

Run the executable from a directory containing `config.json`, or copy/update the repository configuration at runtime:

```json
{
  "httpAddress": "192.168.1.175",
  "httpPort": 8082,
  "tcpPort": 8083,
  "wsAddress": "192.168.1.175",
  "wsPort": 8081,
  "photoDir": "./photos",
  "photoTimeoutMs": 5000,
  "registerTimeoutMs": 5000,
  "onlineTimeoutSeconds": 30,
  "account": "1",
  "password": "1"
}
```

Replace the example IP address and credentials before deployment. The server listens on HTTP 8082, TCP 8083, and WebSocket 8081 in the checked-in example configuration. UDP heartbeat handling uses the HTTP port setting in the current implementation.

## Run

Place `config.json` next to the executable, then run:

```bash
# Windows
API.exe

# Linux, macOS, or other supported platforms
./API
```

Captured photos are stored in the directory configured by `photoDir`.

## HTTP API

| Method | Endpoint | Description |
|---|---|---|
| `POST` | `/api/login` | Authenticate a client |
| `GET` | `/api/GetID` | Allocate a camera ID |
| `GET` | `/api/camera/list` | List online cameras |
| `GET` | `/api/camera/{id}/frame` | Get the latest JPEG frame |
| `POST` | `/api/camera/{id}/photo` | Request and save a photo |
| `POST` | `/api/camera/{id}/stream/start` | Start streaming |
| `POST` | `/api/camera/{id}/stream/stop` | Stop streaming |
| `GET` | `/api/photo/{photoId}` | Download a saved JPEG |
| `GET` | `/api/photo/list/{deviceId}` | List photos for a device |

Example login request:

```http
POST /api/login
Content-Type: application/json

{
  "Account": "your-account",
  "Password": "your-password"
}
```

## Development Notes

- Keep secrets out of `config.json` or use environment-specific deployment configuration.
- Firewall rules must allow the HTTP, TCP, UDP heartbeat, and WebSocket ports.
- Deploy behind a TLS-enabled reverse proxy when the API is exposed over an untrusted network.
- Built outputs and downloaded SDK resources may appear under the build directory or dependency directories.

## Language Composition

- C — 69%
- C++ — 18.5%
- Perl — 4.8%
- Go Template — 1.6%
- Roff — 1.3%
- CMake — 0.9%
- Other — 3.9%
