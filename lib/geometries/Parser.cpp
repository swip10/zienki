#include "Parser.h"

Parser::Parser(string fPath)
{
    filePath = fPath;
    data.insert(pair<string, string>("mesh", "NULL"));
    data.insert(pair<string, string>("solver", "NULL"));
//    data.insert(pair<string, string>("bc", "NULL"));
    data.insert(pair<string, string>("file", "NULL"));
    data.insert(pair<string, string>("output", "NULL"));
    data.insert(pair<string, string>("fileOuput", "NULL"));
    data.insert(pair<string, string>("phyElem", "NULL"));
}

Parser::~Parser()
{
    ;
}

void Parser::readInpFile()
{
    cout<<endl<<endl;

    string line;
    string pending; // holds a line consumed by an inner loop that the outer loop must still process
    ifstream myfile(filePath);
    cout << "initializing computation from " << endl << "  " << filePath <<endl;
    if (myfile.is_open())
    {
        while (true)
        {
            if (!pending.empty()) {
                line = pending;
                pending.clear();
            } else if (!getline(myfile, line)) {
                break;
            }
            if (line.find("***mesh") != string::npos) {
                char delimiter[] = {' '};
                vector<string> splittedLine = split(line, *delimiter);
                if (!splittedLine.empty())
                   data["mesh"] = splittedLine.back();
            }
            else if (line.find("***solver") != string::npos) {
                char delimiter[] = {' '};
                vector<string> splittedLine = split(line, *delimiter);
                if (!splittedLine.empty())
                   data["solver"] = splittedLine.back();
            }
            else if (line.find("***bc") != string::npos) {
                char delimiter[] = {' '};
                while (true) {
                    if (!getline(myfile, line)) break;
                    // Skip blank lines and comment-only lines
                    size_t first = line.find_first_not_of(" \t\r\n");
                    if (first == string::npos) continue;          // blank
                    if (line.substr(first, 2) == "//") continue;  // comment
                    // A new top-level section starts → save for outer loop and stop
                    if (line.find("***") != string::npos) { pending = line; break; }
                    if (line.find("**") != string::npos) {
                        vector<string> splittedLine = split(line, *delimiter);
                        if (!splittedLine.empty() && splittedLine.size() > 2) {
                            for (vector<string>::iterator fractionLine=splittedLine.begin(); fractionLine<splittedLine.end(); fractionLine++)
                            {
                                if (*fractionLine!="")
                                {
                                    string key = *fractionLine;
                                    key = key.substr(2, key.size());
                                    splittedLine.erase(splittedLine.begin());
                                    bcs.push_back({key, splittedLine});
                                    break;
                                }
                            }
                        }
                    }
                    else
                        break;
                }
            }
            else if (line.find("**phyElem") != string::npos) {
                char delimiter[] = {' '};
                vector<string> splittedLine = split(line, *delimiter);
                // First non-empty token after "**phyElem" is the element name
                // Then parse *key value pairs
                bool name_set = false;
                for (size_t i = 0; i < splittedLine.size(); i++) {
                    if (splittedLine[i].empty() || splittedLine[i] == "**phyElem") continue;
                    if (!name_set && splittedLine[i][0] != '*') {
                        data["phyElem"] = splittedLine[i];
                        name_set = true;
                    }
                    else if (splittedLine[i][0] == '*' && splittedLine[i].size() > 1
                             && i + 1 < splittedLine.size()) {
                        string key = splittedLine[i].substr(1); // remove leading *
                        string val = splittedLine[i + 1];
                        phyElemParams[key] = val;
                        i++; // skip value token
                    }
                }
                if (!name_set && !splittedLine.empty())
                    data["phyElem"] = splittedLine.back();
            }
            else if (line.find("**phyType") != string::npos) {
                char delimiter[] = {' '};
                vector<string> splittedLine = split(line, *delimiter);
                if (!splittedLine.empty())
                   data["phyType"] = splittedLine.back();
            }
            else if (line.find("**feElem") != string::npos) {
                char delimiter[] = {' '};
                vector<string> splittedLine = split(line, *delimiter);
                if (!splittedLine.empty())
                   data["feElem"] = splittedLine.back();
            }
            else if (line.find("***output") != string::npos) {

                getline(myfile, line);
                if (line.find("**vtu") != string::npos) {
                    data["output"] = "vtu";
                    char delimiter[] = {' '};
                    vector<string> splittedLine = split(line, *delimiter);
                    if (!splittedLine.empty())
                        data["fileOutput"] = splittedLine.back();
                }
            }
        }
        myfile.close();
    }
    else cout << "Unable to open file: " << filePath << endl;
    return;
}

vector<string> Parser::split(const string &s, char delim)
{
  stringstream ss(s);
  string item;
  vector<string> elems;
  while (getline(ss, item, delim)) {
      if (item!=to_string(delim))
        elems.push_back(item);
    // elems.push_back(std::move(item)); // if C++11 (based on comment from @mchiasson)
  }
  return elems;
}

string Parser::get_info(const string &s) const
{
    return data.find(s)->second;
}

string Parser::getMeshSuffix() const
{
    string my_str = get_info("mesh");
    vector<string> result;
    stringstream s_stream(my_str);  //create string stream from the string
    while(s_stream.good()) {
        string substr;
        getline(s_stream, substr, '.'); //get first string delimited by comma
        result.push_back(substr);
    }
    return result.back();
}
