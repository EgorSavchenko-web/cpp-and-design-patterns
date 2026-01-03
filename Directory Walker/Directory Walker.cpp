#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>
using namespace std;

// Enums for command type classification
enum class CommandType { DIR, FILE, INVALID };

// Structure to hold parsed command data
struct Command {
    CommandType type;
    vector<string> args;
};

// File metadata attributes using Flyweight pattern
struct FileAttributes {
    string owner;
    string group;
    string extension;
    bool readOnly;
    FileAttributes(string own, string grp, string ext, bool ro)
      : owner(own), group(grp), extension(ext), readOnly(ro) {}
};

// Key structure for Flyweight cache lookup
struct FileAttrKey {
    string owner;
    string group;
    string ext;
    bool ro;
    bool operator==(const FileAttrKey& o) const noexcept {
        return owner == o.owner && group == o.group && ext == o.ext && ro == o.ro;
    }
};

// Custom hasher for FileAttrKey in unordered_map
struct FileAttrKeyHasher {
    size_t operator()(const FileAttrKey& k) const noexcept {
        auto h1 = hash<string>()(k.owner);
        auto h2 = hash<string>()(k.group);
        auto h3 = hash<string>()(k.ext);
        auto h4 = hash<bool>()(k.ro);
        return h1 ^ (h2 << 1) ^ (h3 << 2) ^ (h4 << 3);
    }
};

// Flyweight factory for reusing FileAttributes objects
class FileAttrFactory {
    unordered_map<FileAttrKey, FileAttributes*, FileAttrKeyHasher> attributeCache;
public:
    FileAttributes* get(const string& own, const string& grp, const string& ext, bool ro) {
        FileAttrKey key{own, grp, ext, ro};
        auto it = attributeCache.find(key);
        if (it != attributeCache.end()) return it->second;
        FileAttributes* fa = new FileAttributes(own, grp, ext, ro);
        attributeCache.emplace(key, fa);
        return fa;
    }
};

// Visitor and Iterator patterns for filesystem traversal
class FileSystemVisitor;
struct IteratorResult { int depth; vector<bool> parentLast; bool isLast; class Node* node; };
class FileSystemIterator { public: virtual ~FileSystemIterator() = default; virtual bool hasNext() const = 0; virtual IteratorResult next() = 0; };
class EmptyIterator : public FileSystemIterator { public: bool hasNext() const override { return false; } IteratorResult next() override { throw out_of_range("no more"); } };

// Base Node interface for Composite pattern
class Node {  
public: 
    virtual ~Node() = default; 
    virtual void accept(FileSystemVisitor& v) = 0; 
    virtual FileSystemIterator* createIterator() = 0; 
    virtual const string& getName() const = 0; 
    virtual int64_t getSizeInTenths() const { return 0; } 
};

// Composite node representing a directory
class Folder : public Node {
    int folderId;
    string folderName;
    vector<Node*> subNodes;
public:
    Folder(int id, string name) : folderId(id), folderName(name) {}
    ~Folder() override {
        for (Node* child : subNodes) {
            delete child;
        }
    }
    void addChild(Node* c) { subNodes.push_back(c); }
    const vector<Node*>& getSubNodes() const { return subNodes; }
    int getId() const { return folderId; }
    const string& getName() const override { return folderName; }
    void accept(FileSystemVisitor& v) override;
    FileSystemIterator* createIterator() override;
};

// Leaf node representing a file
class DataFile : public Node {
    string fileName;
    int64_t sizeInTenths;
    FileAttributes* attributes;
public:
    DataFile(string name, int64_t sz, FileAttributes* fa)
      : fileName(name), sizeInTenths(sz), attributes(fa) {}
    const string& getName() const override { return fileName; }
    int64_t getSizeInTenths() const override { return sizeInTenths; }
    void accept(FileSystemVisitor& v) override;
    FileSystemIterator* createIterator() override { return new EmptyIterator(); }
};

// Visitor interface for operations on filesystem nodes
class FileSystemVisitor {  
public: 
    virtual ~FileSystemVisitor() = default; 
    virtual void visit(DataFile& f) = 0; 
    virtual void visit(Folder& d) = 0; 
};

// Concrete visitor for calculating total size
class TotalSizeCalculator : public FileSystemVisitor {
    int64_t totalSizeTenths = 0;
public:
    void visit(DataFile& f) override { totalSizeTenths += f.getSizeInTenths(); }
    void visit(Folder& d) override { for (auto const& c : d.getSubNodes()) c->accept(*this); }
    int64_t getTotalSizeInTenths() const { return totalSizeTenths; }
};

// Visitor pattern implementation
void Folder::accept(FileSystemVisitor& v) { v.visit(*this); }
void DataFile::accept(FileSystemVisitor& v) { v.visit(*this); }

// Iterator for depth-first traversal with tree structure tracking
class FolderTraverser : public FileSystemIterator {
    struct StackItem { Node* node; int depth; vector<bool> parentLast; bool isLast; };
    vector<StackItem> traversalStack;
    bool rootProcessed = false;
    Folder* rootFolder;
public:
    FolderTraverser(Folder* root) : rootFolder(root) {
        auto const& ch = root->getSubNodes();
        for (int i = (int)ch.size() - 1; i >= 0; --i)
            traversalStack.push_back({ ch[i], 1, {}, i == (int)ch.size() - 1 });
    }
    bool hasNext() const override { return !rootProcessed || !traversalStack.empty(); }
    IteratorResult next() override {
        if (!rootProcessed) { rootProcessed = true; return {0, {}, true, rootFolder}; }
        auto item = traversalStack.back();
        traversalStack.pop_back();
        if (auto* folder = dynamic_cast<Folder*>(item.node)) {
            auto const& ch = folder->getSubNodes();
            auto newParents = item.parentLast;
            newParents.push_back(item.isLast);
            for (int i = (int)ch.size() - 1; i >= 0; --i)
                traversalStack.push_back({ ch[i], item.depth + 1, newParents, i == (int)ch.size() - 1 });
        }
        return { item.depth, item.parentLast, item.isLast, item.node };
    }
};

FileSystemIterator* Folder::createIterator() { return new FolderTraverser(this); }

// Helper functions for command parsing
vector<string> tokenize(const string& s) {
    vector<string> tokens;
    string token;
    for (char c : s) {
        if (c == ' ') {
            if (!token.empty()) {
                tokens.push_back(token);
                token.clear();
            }
        } else {
            token += c;
        }
    }
    if (!token.empty()) {
        tokens.push_back(token);
    }
    return tokens;
}

string removeWhitespace(string s) {
    auto is_ws = [](unsigned char c) { return c==' '||c=='\t'||c=='\n'||c=='\v'||c=='\f'||c=='\r'; };
    size_t start = 0;
    while (start < s.size() && is_ws((unsigned char)s[start])) ++start;
    size_t end = s.size();
    while (end > start && is_ws((unsigned char)s[end-1])) --end;
    return s.substr(start, end - start);
}

// Converts size string to tenths of KB (e.g., "1.2" -> 12 tenths)
bool parseSizeToTenths(const string& str, int64_t& out) {
    out = 0;
    size_t i = 0;
    while (i < str.size() && str[i] >= '0' && str[i] <= '9') {
        out = out * 10 + (str[i++] - '0');
    }
    out *= 10;
    if (i < str.size() && str[i] == '.') {
        ++i;
        if (i < str.size() && str[i] >= '0' && str[i] <= '9') out += (str[i] - '0');
    }
    return true;
}

pair<string,string> separateFilenameAndExtension(const string& fn) {
    auto pos = fn.rfind('.', fn.size());
    if (pos == string::npos) return {fn, ""};
    return {fn.substr(0, pos), fn.substr(pos + 1)};
}

string joinTokens(const vector<string>& tokens, size_t start, size_t end) {
    string s;
    for (size_t i = start; i < end; ++i) {
        if (i > start) s += ' ';
        s += tokens[i];
    }
    return s;
}

// Parses input line into Command structure
Command parseCommand(const string& line) {
    vector<string> tokens = tokenize(line);
    if (tokens.empty()) return {CommandType::INVALID, {}};
    string cmd = tokens[0];
    if (cmd == "DIR") {
        return {CommandType::DIR, vector<string>(tokens.begin() + 1, tokens.end())};
    } else if (cmd == "FILE") {
        return {CommandType::FILE, vector<string>(tokens.begin() + 1, tokens.end())};
    } else {
        return {CommandType::INVALID, {}};
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Initialize filesystem structure
    Folder* rootFolder = new Folder(0, ".");
    unordered_map<int, Folder*> folderMap;
    folderMap[0] = rootFolder;

    int numCommands;
    if (!(cin >> numCommands)) {
        delete rootFolder;
        return 0;
    }
    string line;
    getline(cin, line);

    FileAttrFactory attrFactory;

    // Process commands
    for (int i = 0; i < numCommands; ++i) {
        getline(cin, line);
        if (line.empty()) continue;
        Command cmd = parseCommand(line);
        if (cmd.type == CommandType::INVALID) continue;
        
        // Directory creation command
        if (cmd.type == CommandType::DIR) {
            if (cmd.args.size() < 2) continue;
            int id;
            try {
                id = stoi(cmd.args[0]);
            } catch (...) {
                continue;
            }
            int parent = 0;
            string name;
            if (cmd.args.size() >= 2) {
                string parent_str = cmd.args[1];
                try {
                    parent = stoi(parent_str);
                    if (cmd.args.size() > 2) {
                        name = joinTokens(cmd.args, 2, cmd.args.size());
                    }
                } catch (...) {
                    name = joinTokens(cmd.args, 1, cmd.args.size());
                }
            }
            name = removeWhitespace(name);
            if (name.empty() || !folderMap.count(parent)) continue;
            Folder* newFolder = new Folder(id, name);
            folderMap[parent]->addChild(newFolder);
            folderMap[id] = newFolder;
        }
        // File creation command
        else if (cmd.type == CommandType::FILE) {
            if (cmd.args.size() < 5) continue;
            string parent_str = cmd.args[0];
            string r_str = cmd.args[1];
            string owner = cmd.args[2];
            string group = cmd.args[3];
            string sizeStr = cmd.args[4];
            string filename;
            if (cmd.args.size() > 5) {
                filename = joinTokens(cmd.args, 5, cmd.args.size());
            }
            filename = removeWhitespace(filename);
            if (filename.empty()) continue;
            
            int parent;
            try {
                parent = stoi(parent_str);
            } catch (...) {
                continue;
            }
            if (!folderMap.count(parent)) continue;
            
            bool ro = r_str[0] == 'T';
            int64_t tenths;
            if (!parseSizeToTenths(sizeStr, tenths)) continue;
            
            auto parts = separateFilenameAndExtension(filename);
            FileAttributes* attrs = attrFactory.get(owner, group, parts.second, ro);
            DataFile* newFile = new DataFile(filename, tenths, attrs);
            folderMap[parent]->addChild(newFile);
        }
    }

    // Calculate and display total size
    TotalSizeCalculator sizeCalc;
    rootFolder->accept(sizeCalc);
    int64_t totalSizeTenths = sizeCalc.getTotalSizeInTenths();
    if (totalSizeTenths % 10 == 0)
        cout << "total: " << (totalSizeTenths/10) << "KB\n";
    else
        cout << "total: " << (totalSizeTenths/10) << "." << (totalSizeTenths%10) << "KB\n";

    // Print filesystem tree structure
    FileSystemIterator* it = rootFolder->createIterator();
    while (it->hasNext()) {
        auto res = it->next();
        Node* node = res.node;
        if (res.depth == 0) {
            cout << node->getName() << "\n";
        } else {
            for (int d = 1; d < res.depth; ++d) {
                cout << (res.parentLast[d-1] ? "  " : "│ ");
            }
            cout << (res.isLast ? "└── " : "├── ");
            cout << node->getName();
            if (dynamic_cast<DataFile*>(node)) {
                int64_t t = node->getSizeInTenths();
                if (t % 10 == 0)
                    cout << " (" << (t/10) << "KB)";
                else
                    cout << " (" << (t/10) << "." << (t%10) << "KB)";
            }
            cout << "\n";
        }
    }
    
    // Cleanup
    delete it;
    delete rootFolder;

    return 0;
}