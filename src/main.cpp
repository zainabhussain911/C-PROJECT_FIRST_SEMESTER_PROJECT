#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <fstream>
#include <cctype>
#include <limits>


//          1. DATA STRUCTURES

struct LolBinInfo {
    std::string os;
    std::string legitimate_purpose;
    std::string security_concern;
    std::string defensive_recommendation;
};



class Transformer {
public:
    
    static std::string insert_chars(const std::string& cmd) {
        std::string result = "";
        for (int i = 0; i < (int)cmd.length(); i++) {
            char c = cmd[i];
            result += c;
            if (c != ' ') result += "_"; 
        }
        
        if (!result.empty() && result[result.length() - 1] == '_') {
            result.erase(result.length() - 1); 
        }
        return result;
    }

    
    static std::string env_var_sub(const std::string& cmd) {
        std::string result = cmd;
        size_t pos = result.find("whoami");
        if (pos != std::string::npos) {
            result.replace(pos, 6, "%windir%\\system32\\whoami.exe");
        }
        return result;
    }

    //  Base64 Encoding
    static std::string base64_encode(const std::string &in) {
        std::string out;
        std::string chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
        int val = 0, valb = -6;
        for (int i = 0; i < (int)in.length(); i++) {
            unsigned char c = in[i];
            val = (val << 8) + c;
            valb += 8;
            while (valb >= 0) {
                out.push_back(chars[(val >> valb) & 0x3F]);
                valb -= 6;
            }
        }
        if (valb > -6) out.push_back(chars[((val << 8) >> (valb + 8)) & 0x3F]);
        while (out.size() % 4) out.push_back('=');
        return out;
    }

    //  Case Transformation
    static std::string to_upper(const std::string& cmd) {
        std::string result = cmd;
        for (int i = 0; i < (int)result.length(); i++) {
            result[i] = std::toupper(result[i]);
        }
        return result;
    }

    // 5. Whitespace Transformation
    static std::string add_whitespace(const std::string& cmd) {
        std::string result = "";
        for (int i = 0; i < (int)cmd.length(); i++) {
            char c = cmd[i];
            result += c;
            if (c == ' ') result += "   "; 
        }
        return result;
    }
};


// 3. DETECTION SIMULATOR

class Detector {
public:
    static bool check_detection(const std::string& cmd, const std::string& keyword) {
        return cmd.find(keyword) != std::string::npos;
    }
};


// 4. LOLBIN DATABASE

class LolBinDatabase {
public:
    static void display_database() {
        std::map<std::string, LolBinInfo> db;
    
        LolBinInfo info1 = {"Windows", "System administration", "Can execute encoded commands", "Monitor for encoded commands"};
        db["powershell"] = info1;
        
        LolBinInfo info2 = {"Windows", "Manage certificates", "Can download files", "Monitor for unusual network connections"};
        db["certutil"] = info2;

        LolBinInfo info3 = {"Windows", "Command-line interpreter", "Can execute arbitrary commands", "Monitor for unusual child processes"};
        db["cmd.exe"] = info3;

        std::cout << "\n--- LOLBin Information Database ---\n";
        
        // Using iterator instead of 'auto'
        std::map<std::string, LolBinInfo>::iterator it;
        for (it = db.begin(); it != db.end(); ++it) {
            std::cout << "\n[ " << it->first << " ]\n";
            std::cout << "  OS: " << it->second.os << "\n";
            std::cout << "  Legitimate Purpose: " << it->second.legitimate_purpose << "\n";
            std::cout << "  Security Concern: " << it->second.security_concern << "\n";
            std::cout << "  Defensive Recommendation: " << it->second.defensive_recommendation << "\n";
        }
        std::cout << "---------------------------------\n";
    }
};


// 5. MITRE ATT&CK MAPPING

void display_mitre() {
    std::cout << "\n--- MITRE ATT&CK Mapping ---\n";
    std::cout << "T1218 - System Binary Proxy Execution:\n";
    std::cout << "Adversaries may abuse a trusted system binary to execute malicious code.\n\n";
    std::cout << "T1027.010 - Command Obfuscation:\n";
    std::cout << "Adversaries may obfuscate commands to make detection difficult.\n";
    std::cout << "----------------------------\n";
}


// 6. REPORT GENERATOR


void generate_report(const std::string& original, const std::vector<std::pair<std::string, std::string> >& transformations, const std::vector<std::pair<std::string, bool> >& detections) {
    std::ofstream file("LOLBinRunner_Report.txt");
    if (!file) {
        std::cerr << "Error creating report file!\n";
        return;
    }
    
    file << "====== LOLBinRunner Educational Report ======\n\n";
    file << "Original Command: " << original << "\n\n";
    
    file << "--- Transformations ---\n";
    for (int i = 0; i < (int)transformations.size(); i++) {
        file << transformations[i].first << ": " << transformations[i].second << "\n";
    }
    
    file << "\n--- Detection Results ---\n";
    for (int i = 0; i < (int)detections.size(); i++) {
        file << detections[i].first << ": " << (detections[i].second ? "DETECTED" : "MISSED") << "\n";
    }
    
    file << "\n--- Educational Conclusion ---\n";
    file << "Basic keyword rules can be bypassed by text transformations.\n";
    file << "=============================================\n";
    
    file.close();
    std::cout << "\n[+] Report saved to 'LOLBinRunner_Report.txt'\n";
}

// Helper function to replace the Lambda
void add_transform_log(std::vector<std::pair<std::string, std::string> >& vec, const std::string& name, const std::string& val) {
    vec.push_back(std::make_pair(name, val));
    std::cout << name << ": " << val << "\n";
}


// 7. MAIN MENU


void display_menu() {
    std::cout << "\n========== LOLBinRunner ==========\n";
    std::cout << "[1] Enter a Command\n";
    std::cout << "[2] Select a Sample Command\n";
    std::cout << "[3] Generate Transformations\n";
    std::cout << "[4] Analyze Command\n";
    std::cout << "[5] View LOLBin Database\n";
    std::cout << "[6] View MITRE ATT&CK Mapping\n";
    std::cout << "[7] Generate Report\n";
    std::cout << "[0] Exit\n";
    std::cout << "==================================\n";
    std::cout << "Select an option: ";
}

int main() {
    std::string current_command = "";
    std::vector<std::pair<std::string, std::string> > current_transformations;
    std::vector<std::pair<std::string, bool> > current_detections;
    
    std::vector<std::string> samples;
    samples.push_back("whoami");
    samples.push_back("whoami /all");
    samples.push_back("hostname");
    samples.push_back("ipconfig");
    
    int choice;
    bool running = true;

    std::cout << "Welcome to LOLBinRunner!\n";

    while (running) {
        display_menu();
        
        while (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a number: ";
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        switch (choice) {
            case 1: {
                std::cout << "Enter a harmless command: ";
                std::getline(std::cin, current_command);
                if (current_command.empty()) {
                    std::cout << "[-] Command cannot be empty.\n";
                } else {
                    std::cout << "[+] Command stored: " << current_command << "\n";
                    current_transformations.clear();
                    current_detections.clear();
                }
                break;
            }
            case 2: {
                std::cout << "\n--- Sample Commands ---\n";
                for (int i = 0; i < (int)samples.size(); i++) {
                    std::cout << "[" << i + 1 << "] " << samples[i] << "\n";
                }
                std::cout << "Select a sample (1-" << samples.size() << "): ";
                int sample_choice;
                std::cin >> sample_choice;
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                
                if (sample_choice >= 1 && sample_choice <= (int)samples.size()) {
                    current_command = samples[sample_choice - 1];
                    std::cout << "[+] Sample stored: " << current_command << "\n";
                    current_transformations.clear();
                    current_detections.clear();
                } else {
                    std::cout << "[-] Invalid selection.\n";
                }
                break;
            }
            case 3: {
                if (current_command.empty()) {
                    std::cout << "[-] Please enter a command first.\n";
                    break;
                }
                current_transformations.clear();
                std::cout << "\n--- Generated Transformations ---\n";
                
                add_transform_log(current_transformations, "Original", current_command);
                add_transform_log(current_transformations, "Char Insertion", Transformer::insert_chars(current_command));
                add_transform_log(current_transformations, "Env Var Sub", Transformer::env_var_sub(current_command));
                add_transform_log(current_transformations, "Base64", Transformer::base64_encode(current_command));
                add_transform_log(current_transformations, "Uppercase", Transformer::to_upper(current_command));
                add_transform_log(current_transformations, "Whitespace", Transformer::add_whitespace(current_command));
                
                std::cout << "---------------------------------\n";
                break;
            }
            case 4: {
                if (current_command.empty() || current_transformations.empty()) {
                    std::cout << "[-] Please generate transformations first.\n";
                    break;
                }
                current_detections.clear();
                std::cout << "\n--- Detection Simulator ---\n";
                std::cout << "Rule: Match '" << current_command << "'\n\n";
                
                for (int i = 0; i < (int)current_transformations.size(); i++) {
                    bool detected = Detector::check_detection(current_transformations[i].second, current_command);
                    current_detections.push_back(std::make_pair(current_transformations[i].first, detected));
                    
                    if (detected) {
                        std::cout << current_transformations[i].first << ": DETECTED\n";
                    } else {
                        std::cout << current_transformations[i].first << ": MISSED\n";
                    }
                }
                std::cout << "---------------------------\n";
                break;
            }
            case 5:
                LolBinDatabase::display_database();
                break;
            case 6:
                display_mitre();
                break;
            case 7:
                if (current_transformations.empty()) {
                    std::cout << "[-] Please generate transformations first.\n";
                } else {
                    generate_report(current_command, current_transformations, current_detections);
                }
                break;
            case 0:
                std::cout << "Exiting...\n";
                running = false;
                break;
            default:
                std::cout << "[-] Invalid option.\n";
        }
    }

    return 0;
}
