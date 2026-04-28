#include "ReaderMsh.h"

Declare_Object(Reader,ReaderMsh,msh);

ReaderMsh::ReaderMsh() : Reader()
{
    ;
}

void ReaderMsh::readFile(MESH *mesh, Parser *parser)
{


    filePath = parser->get_info("mesh");
    string elemType; elemType = parser->get_info("phyElem");

    string line;
    ifstream myfile (filePath);
    if (!myfile.is_open()) {
        cout << "Unable to open file " << filePath << endl;
        return;
    }

    // Detect MSH version
    getline(myfile, line); // $MeshFormat
    getline(myfile, line); // version ...
    double mshVersion = stod(line.substr(0, line.find(' ')));
    getline(myfile, line); // $EndMeshFormat

    if (mshVersion >= 4.0)
        readFileMsh4(mesh, myfile, elemType);
    else
        readFileMsh2(mesh, myfile, elemType);

    myfile.close();
}

// ============================================================
// MSH 2.x reader (original)
// ============================================================
void ReaderMsh::readFileMsh2(MESH *mesh, ifstream &myfile, const string &elemType)
{
    string line;
    char delimiter[] = {' '};
    map<string, vector<int>> boundaries;

    while (getline(myfile, line))
    {
        if (line.find("$PhysicalNames") != string::npos) {
            getline(myfile, line);
            int nbBoundaries = stoi(line);
            for (int i = 0; i < nbBoundaries; i++)
            {
                getline(myfile, line);
                vector<string> cutLine = splitLine(line, *delimiter);
                vector<int> u;
                u.push_back(stoi(cutLine[1]));
                u.push_back(stoi(cutLine[0]));
                string key = cutLine[2].substr(1, cutLine[2].size() - 2);
                boundaries[key] = u;
            }
        }
        else if (line.find("$Nodes") != string::npos) {
            unsigned dim;
            auto p = boundaries.find("all");
            if (p != boundaries.end())
                dim = p->second[1];
            else
                cout << "enable to find base mesh 'all' in msh file " << endl;

            getline(myfile, line);
            int nbNodes = stoi(line);
            for (int i = 0; i < nbNodes; i++)
            {
                getline(myfile, line);
                vector<double> cutLine = splitLineDouble(line, *delimiter);
                if (!cutLine.empty()) {
                    vector<double> vec;
                    for (unsigned int j = 1; j < dim + 1; j++)
                        vec.push_back(cutLine[j]);
                    NODE *node = new NODE(&vec);
                    mesh->add_node(node);
                }
            }
        }
        else if (line.find("$Elements") != string::npos) {
            int bmesh = boundaries.size();
            auto p = boundaries.find("all");
            if (p != boundaries.end())
                bmesh = p->second[0];
            else
                cout << "enable to find base mesh 'all' in msh file " << endl;

            getline(myfile, line);
            int nbElements = stoi(line);
            for (int i = 0; i < nbElements; i++)
            {
                getline(myfile, line);
                vector<int> sLine = splitLineInt(line, *delimiter);
                if (sLine[3] == bmesh) {
                    if (sLine[1] != 2)
                        cout << "enable to load the mesh if not in 2D " << endl;

                    std::vector<NODE*> nds;
                    std::vector<int> ids;
                    for (unsigned int j = 5; j < sLine.size(); j++)
                        ids.push_back(sLine[j] - 1);
                    mesh->get_nodes(ids, nds);
                    ELEMENT* elem = Create_Object(ELEMENT, elemType);
                    elem->set_nodes(&nds);
                    mesh->add_elem(elem);
                }
                else {
                    string boundary_key = findKeyFromBoundaries(sLine[3], boundaries);
                    if (!boundary_key.empty() && boundary_key != "all") {
                        std::vector<NODE*> nds;
                        std::vector<int> ids;
                        for (unsigned int j = 5; j < sLine.size(); j++)
                            ids.push_back(sLine[j] - 1);
                        mesh->get_nodes(ids, nds);
                        ELEMENT* belem = new ELEMENT();
                        belem->set_nodes(&nds);
                        mesh->add_boundary_elem(boundary_key, belem);
                    }
                }
            }
        }
    }
}

// ============================================================
// MSH 4.x reader
// ============================================================
void ReaderMsh::readFileMsh4(MESH *mesh, ifstream &myfile, const string &elemType)
{
    string line;
    char delimiter[] = {' '};
    map<string, vector<int>> boundaries;       // name → {physTag, dim}
    // entity→physical mapping:  (entityDim, entityTag) → physicalTag
    map<pair<int,int>, int> entityToPhysical;
    int surfacePhysTag = -1;  // physical tag of "all" (the 2D surface)

    while (getline(myfile, line))
    {
        // --- Physical Names (same format as MSH2) ---
        if (line.find("$PhysicalNames") != string::npos) {
            getline(myfile, line);
            int nb = stoi(line);
            for (int i = 0; i < nb; i++) {
                getline(myfile, line);
                vector<string> cutLine = splitLine(line, *delimiter);
                int dim = stoi(cutLine[0]);
                int tag = stoi(cutLine[1]);
                string name = cutLine[2].substr(1, cutLine[2].size() - 2);
                vector<int> u = {tag, dim};
                boundaries[name] = u;
            }
            auto p = boundaries.find("all");
            if (p != boundaries.end())
                surfacePhysTag = p->second[0];
            else
                cout << "Cannot find physical group 'all' in msh file" << endl;
        }
        // --- Entities: build entityTag → physicalTag map ---
        else if (line.find("$Entities") != string::npos) {
            getline(myfile, line);
            vector<int> header = splitLineInt(line, *delimiter);
            int nPoints  = header[0];
            int nCurves  = header[1];
            int nSurfs   = header[2];
            int nVols    = (header.size() > 3) ? header[3] : 0;

            // Points: tag x y z numPhysTags [physTags...]
            for (int i = 0; i < nPoints; i++) {
                getline(myfile, line);
                // points don't carry elements, skip
            }
            // Curves: tag xmin ymin zmin xmax ymax zmax numPhysTags [physTags...] numBound [boundTags...]
            for (int i = 0; i < nCurves; i++) {
                getline(myfile, line);
                vector<double> vals = splitLineDouble(line, *delimiter);
                int eTag = (int)vals[0];
                int nPhys = (int)vals[7];
                if (nPhys > 0) {
                    int physTag = (int)vals[8];
                    entityToPhysical[{1, eTag}] = physTag;
                }
            }
            // Surfaces: tag xmin ymin zmin xmax ymax zmax numPhysTags [physTags...] numBound [boundTags...]
            for (int i = 0; i < nSurfs; i++) {
                getline(myfile, line);
                vector<double> vals = splitLineDouble(line, *delimiter);
                int eTag = (int)vals[0];
                int nPhys = (int)vals[7];
                if (nPhys > 0) {
                    int physTag = (int)vals[8];
                    entityToPhysical[{2, eTag}] = physTag;
                }
            }
            // Volumes
            for (int i = 0; i < nVols; i++) {
                getline(myfile, line);
                vector<double> vals = splitLineDouble(line, *delimiter);
                int eTag = (int)vals[0];
                int nPhys = (int)vals[7];
                if (nPhys > 0) {
                    int physTag = (int)vals[8];
                    entityToPhysical[{3, eTag}] = physTag;
                }
            }
        }
        // --- Nodes ---
        else if (line.find("$Nodes") != string::npos) {
            unsigned dim = 2;
            auto p = boundaries.find("all");
            if (p != boundaries.end())
                dim = p->second[1];

            getline(myfile, line);
            vector<int> header = splitLineInt(line, *delimiter);
            int numEntityBlocks = header[0];
            int numNodes        = header[1];

            // Allocate node storage indexed by tag (1-based)
            int maxTag = header[3];
            vector<vector<double>> nodeCoords(maxTag + 1);

            for (int b = 0; b < numEntityBlocks; b++) {
                getline(myfile, line);
                vector<int> bHeader = splitLineInt(line, *delimiter);
                // entityDim, entityTag, parametric, numNodesInBlock
                int numInBlock = bHeader[3];
                // Read node tags
                vector<int> tags(numInBlock);
                for (int n = 0; n < numInBlock; n++) {
                    getline(myfile, line);
                    tags[n] = stoi(line);
                }
                // Read coordinates
                for (int n = 0; n < numInBlock; n++) {
                    getline(myfile, line);
                    vector<double> coords = splitLineDouble(line, *delimiter);
                    nodeCoords[tags[n]].assign(coords.begin(), coords.begin() + 3);
                }
            }
            // Add nodes to mesh in tag order (1, 2, ..., numNodes)
            for (int t = 1; t <= maxTag; t++) {
                vector<double> vec(nodeCoords[t].begin(), nodeCoords[t].begin() + dim);
                NODE *node = new NODE(&vec);
                mesh->add_node(node);
            }
        }
        // --- Elements ---
        else if (line.find("$Elements") != string::npos) {
            getline(myfile, line);
            vector<int> header = splitLineInt(line, *delimiter);
            int numEntityBlocks = header[0];

            for (int b = 0; b < numEntityBlocks; b++) {
                getline(myfile, line);
                vector<int> bHeader = splitLineInt(line, *delimiter);
                int eDim     = bHeader[0];
                int eTag     = bHeader[1];
                int eType    = bHeader[2];
                int numInBlk = bHeader[3];

                // Look up physical tag for this entity
                int physTag = -1;
                auto it = entityToPhysical.find({eDim, eTag});
                if (it != entityToPhysical.end())
                    physTag = it->second;

                for (int e = 0; e < numInBlk; e++) {
                    getline(myfile, line);
                    vector<int> sLine = splitLineInt(line, *delimiter);
                    // sLine[0] = elementTag, sLine[1..] = node tags

                    if (physTag == surfacePhysTag) {
                        // Volume elements
                        std::vector<int> ids;
                        for (unsigned int j = 1; j < sLine.size(); j++)
                            ids.push_back(sLine[j] - 1);
                        std::vector<NODE*> nds;
                        mesh->get_nodes(ids, nds);
                        ELEMENT* elem = Create_Object(ELEMENT, elemType);
                        elem->set_nodes(&nds);
                        mesh->add_elem(elem);
                    }
                    else if (physTag > 0) {
                        // Boundary elements
                        string boundary_key = findKeyFromBoundaries(physTag, boundaries);
                        if (!boundary_key.empty() && boundary_key != "all") {
                            std::vector<int> ids;
                            for (unsigned int j = 1; j < sLine.size(); j++)
                                ids.push_back(sLine[j] - 1);
                            std::vector<NODE*> nds;
                            mesh->get_nodes(ids, nds);
                            ELEMENT* belem = new ELEMENT();
                            belem->set_nodes(&nds);
                            mesh->add_boundary_elem(boundary_key, belem);
                        }
                    }
                }
            }
        }
    }
}

vector<double> ReaderMsh::splitLineDouble(const string &s, char delim)
{
    stringstream ss(s);
    string item;
    vector<double> elems;
    while (getline(ss, item, delim)) {
        elems.push_back(stod(item));
        // elems.push_back(std::move(item)); // if C++11 (based on comment from @mchiasson)
    }
    return elems;
}

vector<string> ReaderMsh::splitLine(const string &s, char delim)
{
    stringstream ss(s);
    string item;
    vector<string> elems;
    while (getline(ss, item, delim)) {
        elems.push_back(item);
        // elems.push_back(std::move(item)); // if C++11 (based on comment from @mchiasson)
    }
    return elems;
}

vector<int> ReaderMsh::splitLineInt(const string &s, char delim)
{
    stringstream ss(s);
    string item;
    vector<int> elems;
    while (getline(ss, item, delim)) {
        elems.push_back(stod(item));
        // elems.push_back(std::move(item)); // if C++11 (based on comment from @mchiasson)
    }
    return elems;
}

string ReaderMsh::findKeyFromBoundaries(int value_to_search, map<string, vector<int> > boundaries)
{
    for (auto it = boundaries.begin(); it != boundaries.end(); ++it)
        if (it->second[0] == value_to_search)  // second[0] = physical tag
            return it->first;
    return "";
}
