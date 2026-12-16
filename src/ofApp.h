#pragma once
#include "ofMain.h"
#include <vector> 

class ofApp : public ofBaseApp {
public:
	void setup() override;
	void update() override;
	void draw() override;
	void exit() override;
	void keyPressed(int key) override;
	void keyReleased(int key) override;
	void mouseMoved(int x, int y) override;
	void mouseDragged(int x, int y, int button) override;
	void mousePressed(int x, int y, int button) override;
	void mouseReleased(int x, int y, int button) override;
	void mouseScrolled(int x, int y, float scrollX, float scrollY) override;
	void mouseEntered(int x, int y) override;
	void mouseExited(int x, int y) override;
	void windowResized(int w, int h) override;
	void dragEvent(ofDragInfo dragInfo) override;
	void gotMessage(ofMessage msg) override;

	// Search bar
	string cityInput = "";
	bool searchActive = false;
	ofRectangle searchBox;
	ofRectangle searchButton;

	// Temperature unit toggle
	bool useFahrenheit = false;
	ofRectangle unitButton;
	void drawUnitToggle();
	string formatTemperature(float celsius) const;
	
	// Recent search history
	std::vector<string> recentSearches;
	std::vector<ofRectangle> recentSearchButtons;

	void addRecentSearch(const string& city);
	void drawRecentSearches();

	// Typography
	ofTrueTypeFont titleFont;
	ofTrueTypeFont headingFont;
	ofTrueTypeFont bodyFont;
	ofTrueTypeFont temperatureFont;
	ofTrueTypeFont smallFont;

	// Interface colours
	ofColor backgroundColor = ofColor(16, 30, 51);
	ofColor cardColor = ofColor(32, 55, 83);
	ofColor accentColor = ofColor(52, 127, 224);
	ofColor mutedColor = ofColor(165, 185, 213);

	// Interface functions
	void drawSearchBar();
	void drawCurrentWeather();
	void drawForecast();
	void drawWelcomeScreen();
	void drawText(ofTrueTypeFont& font, const string& text, float x, float y);

	// Weather API
	string apiKey;
	void fetchWeather();

	// Current weather information
	string cityName = "";
	string country = "";
	string weatherCondition = "";
	float temperature = 0;
	float feelsLike = 0;
	float windSpeed = 0;
	int humidity = 0;

	// Current weather icon
	ofImage currentWeatherIcon;
	bool currentIconLoaded = false;
	bool loadWeatherIcon(string iconUrl, ofImage& icon);

	// Forecast data structure
	struct ForecastDay {
		string date;
		string condition;
		float maxTemp = 0;
		float minTemp = 0;
		int chanceOfRain = 0;
		ofImage weatherIcon;
		bool iconLoaded = false;
	};
	std::vector<ForecastDay> forecastDays;

	// Application status
	bool weatherLoaded = false;
	string errorMessage = "";
};

