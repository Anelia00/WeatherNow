# WeatherNow

## Project Overview

WeatherNow is a desktop weather application developed using C++ and openFrameworks for the CodeLab II Assessment 2.

The application integrates WeatherAPI.com to provide real-time weather information and a three-day weather forecast for locations worldwide. It features a modern graphical user interface designed to provide a simple and interactive user experience.

## Features
 
- Interactive city search
- Real-time weather information
- Three-day weather forecast
- Current and feels-like temperatures
- Humidity and wind speed information
- Weather condition icons
- Daily minimum and maximum temperatures
- Chance of rain
- Celsius and Fahrenheit temperature conversion
- Recent search history
- Clickable recent search buttons
- Automatic duplicate prevention
- Maximum of five recent searches
- Input validation and error handling
- Network failure handling

## Technologies Used

| Technology | Purpose |
|---|---|
| C++ | Application programming |
| openFrameworks 0.12.1 | Graphical user interface and application framework |
| WeatherAPI.com | Real-time weather and forecast data |
| JSON | Processing API responses |
| Xcode | Development environment |
| Git and GitHub | Version control and source code management |

## System Requirements

- macOS
- Xcode
- openFrameworks 0.12.1 for macOS
- Active internet connection
- WeatherAPI.com API key

## Installation Instructions

1. Download openFrameworks 0.12.1 for macOS from https://openframeworks.cc/download/.
2. Extract the downloaded openFrameworks folder.
3. Download or clone this GitHub repository.
4. Place the WeatherNow project folder inside the openFrameworks `apps/myApps/` directory.
5. Open `WeatherNow.xcodeproj` using Xcode.
6. Configure the WeatherAPI key using the instructions below.
7. Build and run the application using Command + R.

## API Configuration

WeatherNow requires a WeatherAPI.com API key to retrieve live weather information.

For security reasons, the developer's personal API key is not included in this repository.

To configure the API:

1. Visit https://www.weatherapi.com/signup.aspx.
2. Create a free WeatherAPI account.
3. Copy your personal API key from the account dashboard.
4. Open the WeatherNow project in Xcode.
5. Select Product → Scheme → Edit Scheme.
6. Select Run from the left-hand menu.
7. Open the Arguments tab.
8. Under Environment Variables, add a new variable.
9. Set the variable name to `WEATHER_API_KEY`.
10. Set its value to your personal WeatherAPI key and ensure the variable is enabled.
11. Close the settings window and run the application.

## How to Use

1. Launch WeatherNow.
2. Click the search field.
3. Enter a city name, such as London, Dubai or New York.
4. Click Search or press Enter.
5. View the current weather information and three-day forecast.
6. Use the C/F toggle to change the temperature measurement unit.
7. Click a previously searched city to retrieve its weather information again.

## Project Structure

- `src/main.cpp` – Application entry point.
- `src/ofApp.h` – Class declarations, variables and data structures.
- `src/ofApp.cpp` – Application logic, interface, API integration and user interaction.
- `bin/data/` – Application resource directory.
- `WeatherNow.xcodeproj` – Xcode project configuration.
- `.gitignore` – Excludes unnecessary files and sensitive local settings.

## Application Testing

The application was manually tested across 17 functional test scenarios, including:

- Valid and invalid city searches
- Empty search input
- Weather forecast display
- Temperature conversion
- Recent search history
- Duplicate prevention
- Network connection failure
- Recovery after restoring the internet connection
- Application restart

All 17 planned functional tests passed during development.

## Known Limitations

- An active internet connection is required to retrieve weather information.
- The application requires a valid WeatherAPI key.
- Recent search history is stored temporarily and resets when the application closes.
- Weather information depends on the availability of the external API.
- Network requests may temporarily delay the graphical interface.
- The application was developed and tested on macOS.

## Future Improvements

- Persistent search history
- Automatic location detection
- Hourly weather forecasts
- Favourite locations
- Improved responsive interface
- Asynchronous API requests
- Additional weather information

## References

- openFrameworks: https://openframeworks.cc/
- openFrameworks Documentation: https://openframeworks.cc/documentation/
- WeatherAPI Documentation: https://www.weatherapi.com/docs/
- C++ Reference: https://en.cppreference.com/
- GitHub Documentation: https://docs.github.com/

## Author

Anelia Tomova
BSU ID - 583849

CodeLab II – Assessment 2

Bath Spa University

2026/2027 Academic Year
