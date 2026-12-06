#include <iostream>
#include <string>   
#include <fstream>  
#include <cstdlib>  

using namespace std;

int main() {

    // API key
    string apiKey = "";

    int choice = 0;
    string userInput;

    cout << "         Welcome to HerMind AI  Chatbot        " << endl;
    cout << "   Your Mental Wellness & Focus Companion " << endl;
    cout << "Disclaimer: I am an AI, not a doctor. I cannot diagnose conditions or replace professional care." << endl;

    // Main program loop (keeps running until user chooses Option 3)
    while (choice != 3) {
        cout << "\n MAIN MENU " << endl;
        cout << "1. Talk to HerMind AI (Stress, Overthinking, Emotions)" << endl;
        cout << "2. Crisis & Professional Support Helplines" << endl;
        cout << "3. Exit" << endl;
        cout << "Enter your choice (1-3): ";


        // Prevents an infinite loop if the user types letters instead of a number
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "\nInvalid input. Please enter a number from 1 to 3." << endl;

        }

        
        cin.ignore( );

        switch (choice) {
            case 1: {
                cout << "\nType 'back' anytime to return to the Main Menu." << endl;

                // Chat loop
                while (true) {
                    cout << "\nYou: ";
                    getline(cin, userInput); 


                    if (userInput == "back" || userInput == "BACK") {
                        break; // Exits the chat loop
                    }



                    
                    // .find() checks if a word exists inside the user's sentence for security 
                    if (userInput.find("suicide") != string::npos ||
                        userInput.find("kill myself") != string::npos) {




                        cout << "\n[IMPORTANT SUPPORT MESSAGE]" << endl;
                        cout << "It sounds like you are going through a very difficult time." << endl;
                        cout << "Please reach out to someone who can help right now:" << endl;
                        cout << "- Pakistan (Umang Helpline): 0311-7786264" << endl;
                        cout << "- International: Text HOME to 741741 or call your local emergency number." << endl;
                        continue; // Skips the AI and goes back to the top of the loop
                    }

                    // Clean out characters from user input so they don't break request.json
                    for (size_t i = 0; i < userInput.length(); i++) {
                        if (userInput[i] == '"') {
                            userInput[i] = '\'';
                        } else if (userInput[i] == '\\') {
                            userInput[i] = '/';
                        } else if (userInput[i] == '\r' || userInput[i] == '\t') {
                            userInput[i] = ' ';
                        }
                    }

                    cout << "HerMind AI is thinking..." << endl;

                    // Giving instructions to AI
                    string systemRule =
    "You are HerMind AI, an assistant exclusively for mental wellness. "
    "You only discuss emotional awareness, everyday stress, "
    "overthinking, focus, and general mental wellbeing. "
    "If a question is unrelated to mental wellness, politely "
    "explain that you can only help with mental wellness topics. "
    "Never diagnose or replace professional care. "
    "Keep answers under 4 short sentences.";

                    string fullPrompt = systemRule + userInput;

                    // Build the JSON data file to send to Google
                    ofstream requestFile("request.json");
                    requestFile << "{\"contents\": [{\"parts\": [{\"text\": \"" << fullPrompt << "\"}]}]}";
                    requestFile.close();

                    // Build the curl command to send request.json to Gemini and save reply to response.txt
                    string command = "curl -s -H \"Content-Type: application/json\" "
                                     "-H \"x-goog-api-key: " + apiKey + "\" "
                                     "-d @request.json "
                                     "\"https://generativelanguage.googleapis.com/v1beta/models/gemini-3.5-flash-lite:generateContent\" > response.txt";

                    // Run the command behind the scenes
                    system(command.c_str());

                    // Read the reply back from response.txt
                    ifstream responseFile("response.txt");
                    string line;
                    string fullResponse = "";
                    while (getline(responseFile, line)) {
                        fullResponse += line;
                    }
                    responseFile.close();

                    // String Manipulation (.find and .substr)
                    // Gemini returns extra JSON around the answer. We find where "text": " starts
                    // and cut out just the AI's message.
                    size_t textPos = fullResponse.find("\"text\": \"");
                    size_t offset = 9;
                    if (textPos == string::npos) {
                        textPos = fullResponse.find("\"text\":\"");
                        offset = 8;
                    }

                    if (textPos != string::npos) {
                        size_t start = textPos + offset;
                        size_t end = fullResponse.find("\"", start);

                        // Handle escaped quotes inside the AI's reply
                        while (end != string::npos && end > start && fullResponse[end - 1] == '\\') {
                            end = fullResponse.find("\"", end + 1);
                        }

                        if (end != string::npos) {
                            string aiReply = fullResponse.substr(start, end - start);

                            // Clean up "\n" formatting characters into real line breaks
                            size_t nPos = 0;
                            while ((nPos = aiReply.find("\\n", nPos)) != string::npos) {
                                aiReply.replace(nPos, 2, "\n");
                                nPos += 1;
                            }

                            // Clean up \" formatting characters into normal quotes
                            size_t index = 0;
                            while ((index = aiReply.find("\\\"", index)) != string::npos) {
                                aiReply.replace(index, 2, "\"");
                                index += 1;
                            }

                            cout << "\nHerMind AI: " << aiReply << endl;
                        } else {
                            cout << "\n[Error]: Received an incomplete response from MindSpace AI." << endl;
                        }
                    } else {
                        cout << "\n[Error]: Could not connect to HerMind AI." << endl;
                        if (fullResponse.empty()) {
                            cout << "Details: No response received (check your internet connection or curl installation)." << endl;
                        } else {
                            cout << "API Response: " << fullResponse << endl;
                        }
                    }
                }
                break;
            }

            case 2: {
                cout << "\n--- Support & Helplines ---" << endl;
                cout << "If you are feeling overwhelmed, talking to a real person helps:" << endl;
                cout << "° Umang Pakistan (24/7 Mental Health Helpline): 0311-7786264" << endl;
                cout << "°Rozan Counseling Helpline (Pakistan): 0304-1111741" << endl;
                cout << "°International Crisis Text Line: Text HOME to 741741" << endl;
                break;
            }

            case 3: {
                cout << "\nTake care of yourself. Goodbye!" << endl;
                break;
            }

            default: {
                cout << "\nInvalid choice. Please enter a number from 1 to 3." << endl;
                break;
            }
        }
    }

    return 0;
}