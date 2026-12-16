#include "ofApp.h"
#include <cstdlib> 
#include <iomanip>
#include <sstream>
#include <algorithm>

// Encode city names for the API URL
string encodeCity(const string& city){

	std::ostringstream encoded;

	for(unsigned char c : city){

		if((c >= 'a' && c <= 'z') ||
		   (c >= 'A' && c <= 'Z') ||
		   (c >= '0' && c <= '9') ||
		   c == '-' || c == '_'){

			encoded << c;

		} else {

			encoded << '%'
					<< std::uppercase
					<< std::hex
					<< std::setw(2)
					<< std::setfill('0')
					<< (int)c;
		}
	}

	return encoded.str();
}

//--------------------------------------------------------------
void ofApp::setup(){

	ofSetWindowTitle("WeatherNow");
	ofSetWindowShape(1000, 830);
	ofSetFrameRate(60);
	ofEnableAlphaBlending();

	// Load fonts
	titleFont.load(OF_TTF_SANS, 30);
	headingFont.load(OF_TTF_SANS, 21);
	bodyFont.load(OF_TTF_SANS, 16);
	temperatureFont.load(OF_TTF_SANS, 52);
	smallFont.load(OF_TTF_SANS, 12);

	// Search controls
	searchBox.set(40, 110, 760, 50);
	searchButton.set(815, 110, 145, 50);

	// Temperature unit toggle
	unitButton.set(810, 35, 150, 40);

	// Load API key from environment variable
	const char* key = std::getenv("WEATHER_API_KEY");

	if(key != nullptr){
		apiKey = key;
	}
}

//--------------------------------------------------------------
void ofApp::update(){

}

//--------------------------------------------------------------
void ofApp::drawText(ofTrueTypeFont& font,
					 const string& text,
					 float x, float y){

	if(font.isLoaded()){

		font.drawString(text, x, y);

	} else {

		ofDrawBitmapString(text, x, y);
	}
}

//--------------------------------------------------------------
void ofApp::draw(){

	ofBackground(backgroundColor);

	// Application title
	ofSetColor(255);

	drawText(titleFont,
			 "WeatherNow", 40, 50);

	ofSetColor(mutedColor);

	drawText(bodyFont,
			 "Your daily weather companion",
			 40, 80);

	// Search interface
	drawSearchBar();

	// Temperature unit toggle
	drawUnitToggle();

	// Recent search history
	drawRecentSearches();

	// Display weather results
	if(weatherLoaded){

		drawCurrentWeather();
		drawForecast();

	} else if(errorMessage.empty()){

		drawWelcomeScreen();
	}

	// Display error messages
	if(!errorMessage.empty()){

		ofSetColor(75, 35, 50);
		ofDrawRectRounded(40, 255, 920, 65, 12);

		ofSetColor(255, 145, 145);

		drawText(bodyFont,
				 errorMessage, 60, 295);
	}

	// Footer
	ofSetColor(mutedColor);

	drawText(smallFont,
			 "Powered by WeatherAPI.com",
			 40, 805);
}

//--------------------------------------------------------------
void ofApp::drawSearchBar(){

	// Search field background
	ofSetColor(35, 54, 78);

	ofDrawRectRounded(
		searchBox.x,
		searchBox.y,
		searchBox.width,
		searchBox.height,
		12
	);

	// Highlight active search field
	if(searchActive){

		ofNoFill();
		ofSetLineWidth(2);
		ofSetColor(accentColor);

		ofDrawRectRounded(
			searchBox.x,
			searchBox.y,
			searchBox.width,
			searchBox.height,
			12
		);

		ofFill();
		ofSetLineWidth(1);
	}

	// Search text
	if(cityInput.empty()){

		ofSetColor(mutedColor);

		drawText(bodyFont,
				 "Enter a city name...",
				 60, 142);

	} else {

		ofSetColor(255);

		drawText(bodyFont,
				 cityInput,
				 60, 142);
	}

	// Search button hover effect
	if(searchButton.inside(ofGetMouseX(),
						   ofGetMouseY())){

		ofSetColor(75, 150, 245);

	} else {

		ofSetColor(accentColor);
	}

	ofDrawRectRounded(
		searchButton.x,
		searchButton.y,
		searchButton.width,
		searchButton.height,
		12
	);

	ofSetColor(255);

	drawText(bodyFont,
			 "Search", 855, 142);
}

//--------------------------------------------------------------
// Add a successful search to the history
void ofApp::addRecentSearch(const string& city){

	// Remove duplicate entries
	recentSearches.erase(

		std::remove_if(
			recentSearches.begin(),
			recentSearches.end(),

			[&](const string& existingCity){

				return ofToLower(existingCity)
					== ofToLower(city);
			}
		),

		recentSearches.end()
	);

	// Insert the latest search at the beginning
	recentSearches.insert(
		recentSearches.begin(), city
	);

	// Keep only the five most recent searches
	if(recentSearches.size() > 5){

		recentSearches.resize(5);
	}
}

//--------------------------------------------------------------
// Display recent search buttons
void ofApp::drawRecentSearches(){

	recentSearchButtons.clear();

	ofSetColor(mutedColor);

	drawText(smallFont,
			 "RECENT SEARCHES", 40, 185);

	// Display message when history is empty
	if(recentSearches.empty()){

		drawText(smallFont,
				 "Your recent searches will appear here.",
				 40, 218);

		return;
	}

	// Draw up to five clickable city buttons
	for(size_t i = 0; i < recentSearches.size(); i++){

		float x = 40 + i * 186;
		float y = 195;

		ofRectangle button(x, y, 176, 38);

		recentSearchButtons.push_back(button);

		// Button hover effect
		if(button.inside(ofGetMouseX(),
						 ofGetMouseY())){

			ofSetColor(accentColor);

		} else {

			ofSetColor(cardColor);
		}

		ofDrawRectRounded(
			button.x,
			button.y,
			button.width,
			button.height,
			9
		);

		// Shorten long city names for display
		string label = recentSearches[i];

		if(label.size() > 18){

			label = label.substr(0, 15) + "...";
		}

		ofSetColor(255);

		drawText(smallFont,
				 label,
				 x + 12, y + 24);
	}
}

//--------------------------------------------------------------
void ofApp::drawWelcomeScreen(){

	ofSetColor(cardColor);
	ofDrawRectRounded(40, 260, 920, 280, 20);

	ofSetColor(255);

	drawText(headingFont,
			 "Welcome to WeatherNow",
			 70, 335);

	ofSetColor(mutedColor);

	drawText(bodyFont,
			 "Search for a city to discover its current weather",
			 70, 380);

	drawText(bodyFont,
			 "and three-day forecast.",
			 70, 410);

	drawText(smallFont,
			 "Try London, Dubai, Sofia or New York.",
			 70, 465);
}

//--------------------------------------------------------------
void ofApp::drawCurrentWeather(){

	// Main weather card
	ofSetColor(cardColor);
	ofDrawRectRounded(40, 255, 920, 295, 20);

	// Section label
	ofSetColor(mutedColor);

	drawText(smallFont,
			 "CURRENT WEATHER",
			 65, 285);

	// Location
	ofSetColor(255);

	drawText(headingFont,
			 cityName + ", " + country,
			 65, 320);

	// Large temperature display
	drawText(temperatureFont,
			 formatTemperature(temperature),
			 65, 395);

	// Weather condition
	drawText(headingFont,
			 weatherCondition,
			 65, 435);

	// Feels-like temperature
	ofSetColor(mutedColor);

	drawText(bodyFont,
			 "Feels like " +
			 formatTemperature(feelsLike),
			 65, 465);

	// Current weather icon
	if(currentIconLoaded){

		ofSetColor(255);

		currentWeatherIcon.draw(
			735, 310, 170, 170
		);
	}

	// Divider
	ofSetColor(65, 88, 118);
	ofDrawLine(65, 485, 935, 485);

	// Humidity
	ofSetColor(mutedColor);

	drawText(smallFont,
			 "HUMIDITY",
			 65, 510);

	ofSetColor(255);

	drawText(bodyFont,
			 ofToString(humidity) + "%",
			 65, 535);

	// Wind speed
	ofSetColor(mutedColor);

	drawText(smallFont,
			 "WIND SPEED",
			 350, 510);

	ofSetColor(255);

	drawText(bodyFont,
			 ofToString(windSpeed, 1) + " km/h",
			 350, 535);
}

//--------------------------------------------------------------
void ofApp::drawForecast(){

	ofSetColor(255);

	drawText(headingFont,
			 "3-Day Weather Forecast",
			 40, 590);

	// Create forecast cards
	for(size_t i = 0; i < forecastDays.size(); i++){

		float x = 40 + i * 310;
		float y = 610;

		const ForecastDay& day = forecastDays[i];

		// Card background
		ofSetColor(cardColor);
		ofDrawRectRounded(x, y, 300, 165, 16);

		// Date
		ofSetColor(255);

		drawText(bodyFont,
				 day.date,
				 x + 18, y + 30);

		// Weather condition
		ofSetColor(mutedColor);

		drawText(smallFont,
				 day.condition,
				 x + 18, y + 55);

		// Maximum temperature
		ofSetColor(255, 185, 110);

		drawText(bodyFont,
				 "High: " +
				 formatTemperature(day.maxTemp),
				 x + 18, y + 85);

		// Minimum temperature
		ofSetColor(130, 200, 255);

		drawText(bodyFont,
				 "Low: " +
				 formatTemperature(day.minTemp),
				 x + 18, y + 112);

		// Chance of rain
		ofSetColor(255);

		drawText(smallFont,
				 "Rain chance: " +
				 ofToString(day.chanceOfRain) + "%",
				 x + 18, y + 140);

		// Forecast icon
		if(day.iconLoaded){

			ofSetColor(255);

			day.weatherIcon.draw(
				x + 210,
				y + 65,
				75,
				75
			);
		}
	}
}

//--------------------------------------------------------------
// Convert temperatures for display
string ofApp::formatTemperature(float celsius) const {

	float value = useFahrenheit
		? celsius * 9.0f / 5.0f + 32.0f
		: celsius;

	return ofToString(value, 1)
		+ (useFahrenheit ? " F" : " C");
}

//--------------------------------------------------------------
void ofApp::drawUnitToggle(){

	// Toggle background
	ofSetColor(cardColor);

	ofDrawRectRounded(
		unitButton.x,
		unitButton.y,
		unitButton.width,
		unitButton.height,
		10
	);

	float half = unitButton.width / 2;

	// Highlight selected unit
	ofSetColor(accentColor);

	ofDrawRectRounded(
		unitButton.x + (useFahrenheit ? half : 0) + 3,
		unitButton.y + 3,
		half - 6,
		unitButton.height - 6,
		8
	);

	// Celsius label
	ofSetColor(useFahrenheit ? mutedColor : ofColor(255));

	drawText(bodyFont,
			 "C",
			 unitButton.x + 30,
			 unitButton.y + 27);

	// Fahrenheit label
	ofSetColor(useFahrenheit ? ofColor(255) : mutedColor);

	drawText(bodyFont,
			 "F",
			 unitButton.x + half + 30,
			 unitButton.y + 27);
}

//--------------------------------------------------------------
bool ofApp::loadWeatherIcon(string iconUrl,
							ofImage& icon){

	icon.clear();

	if(iconUrl.empty()){

		return false;
	}

	// Convert relative URL to HTTPS
	if(iconUrl.substr(0, 2) == "//"){

		iconUrl = "https:" + iconUrl;
	}

	try{

		ofHttpResponse response = ofLoadURL(iconUrl);

		if(response.status == 200){

			return icon.load(response.data);
		}

	} catch(...){

		ofLogWarning()
			<< "Unable to load weather icon.";
	}

	return false;
}

//--------------------------------------------------------------
void ofApp::fetchWeather(){

	weatherLoaded = false;
	errorMessage = "";

	forecastDays.clear();

	currentIconLoaded = false;
	currentWeatherIcon.clear();

	// Validate city input
	if(cityInput.find_first_not_of(" \t") == string::npos){

		errorMessage = "Please enter a city name.";
		return;
	}

	// Validate API key
	if(apiKey.empty()){

		errorMessage = "API key is missing.";
		return;
	}

	// Request weather and forecast data
	string url =
		"https://api.weatherapi.com/v1/forecast.json?key="
		+ apiKey
		+ "&q=" + encodeCity(cityInput)
		+ "&days=3&aqi=no&alerts=no";

	try{

		ofHttpResponse response = ofLoadURL(url);

		// Handle API errors
		if(response.status != 200){

			if(response.status == 400){

				errorMessage =
					"City not found. Please try again.";

			} else if(response.status == 401 ||
					  response.status == 403){

				errorMessage =
					"API authentication or access error.";

			} else {

				errorMessage =
					"Unable to retrieve weather data.";
			}

			return;
		}

		// Parse JSON response
		ofJson data =
			ofJson::parse(response.data.getText());

		// Location information
		cityName =
			data["location"]["name"].get<string>();

		country =
			data["location"]["country"].get<string>();

		// Current weather information
		temperature =
			data["current"]["temp_c"].get<float>();

		weatherCondition =
			data["current"]["condition"]["text"]
			.get<string>();

		feelsLike =
			data["current"]["feelslike_c"].get<float>();

		humidity =
			data["current"]["humidity"].get<int>();

		windSpeed =
			data["current"]["wind_kph"].get<float>();

		// Current weather icon
		string currentIconUrl =
			data["current"]["condition"]["icon"]
			.get<string>();

		currentIconLoaded = loadWeatherIcon(
			currentIconUrl,
			currentWeatherIcon
		);

		// Process forecast information
		for(const auto& item :
			data["forecast"]["forecastday"]){

			ForecastDay day;

			day.date =
				item["date"].get<string>();

			day.condition =
				item["day"]["condition"]["text"]
				.get<string>();

			day.maxTemp =
				item["day"]["maxtemp_c"].get<float>();

			day.minTemp =
				item["day"]["mintemp_c"].get<float>();

			day.chanceOfRain =
				item["day"]["daily_chance_of_rain"]
				.get<int>();

			// Forecast weather icon
			string forecastIconUrl =
				item["day"]["condition"]["icon"]
				.get<string>();

			day.iconLoaded = loadWeatherIcon(
				forecastIconUrl,
				day.weatherIcon
			);

			// Store forecast information
			forecastDays.push_back(day);
		}

		weatherLoaded = true;

		// Save successful search to history
		addRecentSearch(cityName + ", " + country);

		ofLogNotice()
			<< "Weather successfully loaded for "
			<< cityName;

		ofLogNotice()
			<< "Forecast days loaded: "
			<< forecastDays.size();

		ofLogNotice()
			<< "Recent searches: "
			<< recentSearches.size();

	} catch(...){

		forecastDays.clear();

		errorMessage =
			"Unable to process weather data.";
	}
}

//--------------------------------------------------------------
void ofApp::keyPressed(int key){

	if(searchActive){

		if(key == OF_KEY_BACKSPACE){

			if(!cityInput.empty()){

				cityInput.pop_back();
			}

		} else if(key == OF_KEY_RETURN){

			searchActive = false;
			fetchWeather();

		} else if(key == OF_KEY_ESC){

			searchActive = false;

		} else if(key >= 32 && key <= 126){

			if(cityInput.size() < 45){

				cityInput += static_cast<char>(key);
			}
		}
	}
}

//--------------------------------------------------------------
void ofApp::mousePressed(int x, int y, int button){

	// Select temperature unit
	if(unitButton.inside(x, y)){

		useFahrenheit =
			x >= unitButton.x + unitButton.width / 2;

		searchActive = false;

		return;
	}

	// Check recent search buttons
	for(size_t i = 0; i < recentSearchButtons.size(); i++){

		if(recentSearchButtons[i].inside(x, y)
		   && i < recentSearches.size()){

			cityInput = recentSearches[i];

			searchActive = false;

			fetchWeather();

			return;
		}
	}

	// Activate search field
	searchActive = searchBox.inside(x, y);

	// Search button
	if(searchButton.inside(x, y)){

		fetchWeather();
	}
}

//--------------------------------------------------------------
void ofApp::exit(){

}

//--------------------------------------------------------------
void ofApp::keyReleased(int key){

}

//--------------------------------------------------------------
void ofApp::mouseMoved(int x, int y){

}

//--------------------------------------------------------------
void ofApp::mouseDragged(int x, int y, int button){

}

//--------------------------------------------------------------
void ofApp::mouseReleased(int x, int y, int button){

}

//--------------------------------------------------------------
void ofApp::mouseScrolled(int x, int y,
						  float scrollX, float scrollY){

}

//--------------------------------------------------------------
void ofApp::mouseEntered(int x, int y){

}

//--------------------------------------------------------------
void ofApp::mouseExited(int x, int y){

}

//--------------------------------------------------------------
void ofApp::windowResized(int w, int h){

}

//--------------------------------------------------------------
void ofApp::gotMessage(ofMessage msg){

}

//--------------------------------------------------------------
void ofApp::dragEvent(ofDragInfo dragInfo){

}

