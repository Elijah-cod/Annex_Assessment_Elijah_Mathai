#include <algorithm>
#include <cctype>
#include <cstdio>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

struct Article {
    string name;
    int comments;
};

/* Call the API for one page and return the response as text. */
string fetchPage(int page) {
    ostringstream command;
    command << "curl -s \"https://jsonmock.hackerrank.com/api/articles?page=" << page << "\"";

    FILE* pipe = popen(command.str().c_str(), "r");
    if (pipe == nullptr) {
        throw runtime_error("Could not open API request");
    }

    string response;
    char buffer[4096];

    while (fgets(buffer, sizeof(buffer), pipe) != nullptr) {
        response += buffer;
    }

    pclose(pipe);
    return response;
}

/* Find a number value in the JSON text.
   If the field is missing or null, use 0. */
int getNumberValue(const string& text, const string& key) {
    size_t keyPosition = text.find("\"" + key + "\"");
    if (keyPosition == string::npos) {
        return 0;
    }

    size_t colonPosition = text.find(':', keyPosition);
    if (colonPosition == string::npos) {
        return 0;
    }

    size_t i = colonPosition + 1;
    while (i < text.size() && isspace(static_cast<unsigned char>(text[i]))) {
        ++i;
    }

    if (text.compare(i, 4, "null") == 0) {
        return 0;
    }

    int value = 0;
    while (i < text.size() && isdigit(static_cast<unsigned char>(text[i]))) {
        value = value * 10 + (text[i] - '0');
        ++i;
    }

    return value;
}

/* Find a string value in the JSON text.
   If the field is missing or null, return an empty string. */
string getStringValue(const string& text, const string& key) {
    size_t keyPosition = text.find("\"" + key + "\"");
    if (keyPosition == string::npos) {
        return "";
    }

    size_t colonPosition = text.find(':', keyPosition);
    if (colonPosition == string::npos) {
        return "";
    }

    size_t start = colonPosition + 1;
    while (start < text.size() && isspace(static_cast<unsigned char>(text[start]))) {
        ++start;
    }

    if (text.compare(start, 4, "null") == 0) {
        return "";
    }

    if (start >= text.size() || text[start] != '"') {
        return "";
    }

    ++start;
    string value;

    while (start < text.size()) {
        if (text[start] == '"' && text[start - 1] != '\\') {
            break;
        }

        value += text[start];
        ++start;
    }

    return value;
}

/* The API response has a data array.
   This function pulls out each article object from that array. */
vector<string> getArticleObjects(const string& response) {
    vector<string> objects;

    size_t dataPosition = response.find("\"data\"");
    if (dataPosition == string::npos) {
        return objects;
    }

    size_t arrayStart = response.find('[', dataPosition);
    if (arrayStart == string::npos) {
        return objects;
    }

    int braceCount = 0;
    bool insideString = false;
    size_t objectStart = string::npos;

    for (size_t i = arrayStart + 1; i < response.size(); ++i) {
        char current = response[i];

        if (current == '"' && (i == 0 || response[i - 1] != '\\')) {
            insideString = !insideString;
        }

        if (insideString) {
            continue;
        }

        if (current == '{') {
            if (braceCount == 0) {
                objectStart = i;
            }
            ++braceCount;
        } else if (current == '}') {
            --braceCount;
            if (braceCount == 0 && objectStart != string::npos) {
                objects.push_back(response.substr(objectStart, i - objectStart + 1));
                objectStart = string::npos;
            }
        } else if (current == ']' && braceCount == 0) {
            break;
        }
    }

    return objects;
}

vector<string> topArticles(int limit) {
    vector<string> answer;
    if (limit <= 0) {
        return answer;
    }

    /* Start with page 1 so we can also read how many total pages exist. */
    string firstPage = fetchPage(1);
    int totalPages = getNumberValue(firstPage, "total_pages");

    vector<Article> articles;

    for (int page = 1; page <= totalPages; ++page) {
        string response;
        if (page == 1) {
            response = firstPage;
        } else {
            response = fetchPage(page);
        }

        vector<string> articleObjects = getArticleObjects(response);

        for (const string& articleText : articleObjects) {
            string title = getStringValue(articleText, "title");
            string storyTitle = getStringValue(articleText, "story_title");
            string name;

            /* Use title first.
               If title is empty, try story_title instead. */
            if (!title.empty()) {
                name = title;
            } else if (!storyTitle.empty()) {
                name = storyTitle;
            } else {
                /* Skip this article if both names are missing. */
                continue;
            }

            int comments = getNumberValue(articleText, "num_comments");
            articles.push_back({name, comments});
        }
    }

    /* Sort by highest comments first.
       If comments are the same, sort by name in reverse alphabetical order. */
    sort(articles.begin(), articles.end(), [](const Article& a, const Article& b) {
        if (a.comments != b.comments) {
            return a.comments > b.comments;
        }
        return a.name > b.name;
    });

    /* Only return as many names as the limit asks for. */
    for (int i = 0; i < limit && i < static_cast<int>(articles.size()); ++i) {
        answer.push_back(articles[i].name);
    }

    return answer;
}
