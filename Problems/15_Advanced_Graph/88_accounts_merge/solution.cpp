/**
 * Accounts Merge - Union-Find with String Mapping
 *
 * ============================================================================
 * CORE INSIGHT
 * ============================================================================
 * Two accounts belong to the same person if they share ANY email.
 * This is a connectivity problem:
 *   - Each email is a node
 *   - Emails in the same account are connected
 *   - Find connected components = merged accounts
 *
 * Challenge: Union-Find uses integer arrays, but emails are strings.
 * Solution: Map each unique email to an integer ID.
 *
 * ============================================================================
 * UNDER THE HOOD: String to ID Mapping
 * ============================================================================
 * We use unordered_map<string, int> to assign IDs:
 *
 *   emailToId["john@mail.com"] = 0
 *   emailToId["john2@mail.com"] = 1
 *   emailToId["mary@mail.com"] = 2
 *
 * Now we can use standard Union-Find with integer parent array.
 *
 * We also need to track which name owns each email:
 *   emailToName["john@mail.com"] = "John"
 *
 * ============================================================================
 * UNDER THE HOOD: Why Union First Email with Others
 * ============================================================================
 * Within one account ["John", "a@m", "b@m", "c@m"]:
 * - All emails belong to same person
 * - We need them all in same component
 *
 * Option 1: Union every pair - O(k^2) unions for k emails
 *   union(a,b), union(a,c), union(b,c)
 *
 * Option 2: Union first with all others - O(k) unions
 *   union(a,b), union(a,c)
 *   Now b and c are connected through a
 *
 * Option 2 is simpler and sufficient.
 *
 * ============================================================================
 * UNDER THE HOOD: Grouping by Root
 * ============================================================================
 * After all unions, emails in same component have same root.
 *
 * We iterate all emails, find each email's root, group them:
 *   components[find(email)] = list of emails with that root
 *
 * Each entry in components map is one merged account.
 *
 * ============================================================================
 * COMPLEXITY
 * ============================================================================
 * Time: O(E * K * alpha(E) + E * log E)
 *   - E = total unique emails
 *   - K = average emails per account
 *   - Mapping and unions: O(E * K * alpha(E))
 *   - Sorting: O(E * log E) - dominates
 *
 * Space: O(E)
 *   - Email to ID map: O(E)
 *   - Email to Name map: O(E)
 *   - Union-Find arrays: O(E)
 *   - Components map: O(E)
 */

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <unordered_map>
#include <algorithm>

/**
 * UnionFind - Standard Union-Find with path compression and union by rank
 */
class UnionFind {
private:
    std::vector<int> parent;
    std::vector<int> rank_;

public:
    explicit UnionFind(int n) : parent(n), rank_(n, 0) {
        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }
    }

    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);  // Path compression
        }
        return parent[x];
    }

    void unite(int x, int y) {
        int rx = find(x), ry = find(y);
        if (rx == ry) return;

        // Union by rank
        if (rank_[rx] < rank_[ry]) std::swap(rx, ry);
        parent[ry] = rx;
        if (rank_[rx] == rank_[ry]) rank_[rx]++;
    }
};

/**
 * accountsMerge - Merge accounts with common emails
 *
 * Algorithm:
 * 1. Assign unique integer ID to each email
 * 2. Track email -> owner name mapping
 * 3. Union all emails within each account
 * 4. Group emails by their root (component)
 * 5. Build result: name + sorted emails for each component
 */
std::vector<std::vector<std::string>> accountsMerge(
        std::vector<std::vector<std::string>>& accounts) {

    std::unordered_map<std::string, int> emailToId;      // Email -> unique ID
    std::unordered_map<std::string, std::string> emailToName;  // Email -> name
    int nextId = 0;

    std::cout << "=== PHASE 1: ASSIGN IDs ===\n";

    // First pass: assign IDs and record names
    for (const auto& account : accounts) {
        const std::string& name = account[0];

        for (size_t i = 1; i < account.size(); i++) {
            const std::string& email = account[i];

            if (emailToId.find(email) == emailToId.end()) {
                emailToId[email] = nextId++;
                std::cout << "  New email: \"" << email << "\" -> ID " << emailToId[email] << "\n";
            }
            emailToName[email] = name;
        }
    }

    std::cout << "\nTotal unique emails: " << nextId << "\n\n";

    // Create Union-Find with appropriate size
    UnionFind uf(nextId);

    std::cout << "=== PHASE 2: UNION EMAILS ===\n";

    // Second pass: union emails within each account
    for (size_t acctIdx = 0; acctIdx < accounts.size(); acctIdx++) {
        const auto& account = accounts[acctIdx];
        std::cout << "Account " << acctIdx << " [" << account[0] << "]: ";

        if (account.size() <= 2) {
            std::cout << "single email, no union needed\n";
            continue;
        }

        // Union first email with all other emails in this account
        const std::string& firstEmail = account[1];
        int firstId = emailToId[firstEmail];

        for (size_t i = 2; i < account.size(); i++) {
            int otherId = emailToId[account[i]];
            std::cout << "union(" << firstId << ", " << otherId << ") ";
            uf.unite(firstId, otherId);
        }
        std::cout << "\n";
    }

    std::cout << "\n=== PHASE 3: GROUP BY ROOT ===\n";

    // Group emails by their root
    std::unordered_map<int, std::vector<std::string>> components;

    for (const auto& pair : emailToId) {
        const std::string& email = pair.first;
        int id = pair.second;
        int root = uf.find(id);

        components[root].push_back(email);
        std::cout << "  \"" << email << "\" (ID " << id << ") -> root " << root << "\n";
    }

    std::cout << "\nNumber of components: " << components.size() << "\n\n";

    std::cout << "=== PHASE 4: BUILD RESULT ===\n";

    // Build result: name + sorted emails for each component
    std::vector<std::vector<std::string>> result;

    for (auto& pair : components) {
        std::vector<std::string>& emails = pair.second;

        // Get name from any email in this component
        std::string name = emailToName[emails[0]];

        // Sort emails
        std::sort(emails.begin(), emails.end());

        // Build account entry: name followed by sorted emails
        std::vector<std::string> merged;
        merged.push_back(name);
        for (const std::string& email : emails) {
            merged.push_back(email);
        }

        result.push_back(merged);

        std::cout << "  Component " << pair.first << " [" << name << "]: ";
        for (size_t i = 1; i < merged.size(); i++) {
            std::cout << merged[i];
            if (i < merged.size() - 1) std::cout << ", ";
        }
        std::cout << "\n";
    }

    return result;
}

/**
 * printResult - Display merged accounts
 */
void printResult(const std::vector<std::vector<std::string>>& result) {
    std::cout << "[\n";
    for (const auto& account : result) {
        std::cout << "  [";
        for (size_t i = 0; i < account.size(); i++) {
            std::cout << "\"" << account[i] << "\"";
            if (i < account.size() - 1) std::cout << ", ";
        }
        std::cout << "]\n";
    }
    std::cout << "]\n";
}

/**
 * main - Parse input and run algorithm
 *
 * Input format:
 *   Line 1: n (number of accounts)
 *   Following n lines: name email1 email2 ... (space-separated)
 */
int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>\n";
        std::cerr << "Format: n\\n name email1 email2 ... (per line)\n";
        return 1;
    }

    std::ifstream fin(argv[1]);
    if (!fin) {
        std::cerr << "Error: Cannot open file " << argv[1] << "\n";
        return 1;
    }

    int n;
    fin >> n;
    fin.ignore();  // Skip newline after number

    std::vector<std::vector<std::string>> accounts;

    std::cout << "=== ACCOUNTS MERGE ===\n";
    std::cout << "Number of accounts: " << n << "\n\n";
    std::cout << "Input accounts:\n";

    for (int i = 0; i < n; i++) {
        std::string line;
        std::getline(fin, line);

        std::vector<std::string> account;
        std::istringstream iss(line);
        std::string token;

        while (iss >> token) {
            account.push_back(token);
        }

        accounts.push_back(account);

        std::cout << "  " << i << ": [" << account[0] << "] ";
        for (size_t j = 1; j < account.size(); j++) {
            std::cout << account[j];
            if (j < account.size() - 1) std::cout << ", ";
        }
        std::cout << "\n";
    }
    std::cout << "\n";

    auto result = accountsMerge(accounts);

    std::cout << "\n=== FINAL RESULT ===\n";
    printResult(result);

    return 0;
}
