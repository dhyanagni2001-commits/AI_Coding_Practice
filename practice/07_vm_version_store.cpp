/*
================================================================================
 AI CODING ROUND — Problem 7: VM OS Version History  (~30 min)
================================================================================

 INTERVIEWER SAYS:
 "We manage a fleet of VMs. Every time a VM is patched, we record its new OS
  version with a timestamp. During incident review, engineers ask: 'What OS
  version was VM X running at time T?' Build that store. Use Copilot if you
  like — I'll ask you about the lookup complexity and the edge cases."

 API:
   class VmVersionStore
     void   record(string vmId, string osVersion, long long timestamp)
     string versionAt(string vmId, long long timestamp)

   - versionAt returns the version from the record with the LARGEST timestamp
     that is <= the query timestamp.
   - No such record (unknown VM, or query before the first record) -> "".
   - For the base problem, timestamps for a given VM arrive strictly increasing.
   - versionAt should be O(log m) where m = records for that VM.

   record("vm-1", "ubuntu-22.04", 10)
   record("vm-1", "ubuntu-24.04", 20)
   versionAt("vm-1",  5)  -> ""
   versionAt("vm-1", 10)  -> "ubuntu-22.04"
   versionAt("vm-1", 15)  -> "ubuntu-22.04"
   versionAt("vm-1", 20)  -> "ubuntu-24.04"
   versionAt("vm-1", 99)  -> "ubuntu-24.04"
   versionAt("vm-9", 99)  -> ""

 FOLLOW-UPS (the interviewer will pick one or two):
   F1. Records can arrive OUT OF ORDER (late-arriving telemetry). Same
       timestamp recorded twice for a VM -> the later call wins.
       Make your store handle this. (Tests below cover it.)
   F2. Add  vector<string> fleetAt(long long t)  -> version of every known VM
       at time t. Complexity?
   F3. Rollback: record "" to mean "decommissioned". What should versionAt return?
   F4. Copilot used upper_bound vs lower_bound — which is right here and why?

 Build & run:  g++ -std=c++17 -Wall 07_vm_version_store.cpp -o p7 && ./p7
================================================================================
*/
#include <iostream>
#include <map>
#include <string>
#include <unordered_map>
#include <vector>
using namespace std;

class VmVersionStore {
public:
    // TODO
    void record(const string& vmId, const string& osVersion, long long timestamp) {
        (void)vmId; (void)osVersion; (void)timestamp;
    }

    // TODO
    string versionAt(const string& vmId, long long timestamp) const {
        (void)vmId; (void)timestamp;
        return "?";
    }

private:
    // TODO: choose your data structure
};

// --------------------------------- TESTS ---------------------------------------
static int g_fail = 0, g_pass = 0;
#define CHECK(cond)                                                          \
    do {                                                                     \
        if (cond) g_pass++;                                                  \
        else { g_fail++; cout << "FAIL line " << __LINE__ << ": " #cond "\n"; } \
    } while (0)

void baseTests() {
    VmVersionStore s;
    s.record("vm-1", "ubuntu-22.04", 10);
    s.record("vm-1", "ubuntu-24.04", 20);
    CHECK(s.versionAt("vm-1", 5) == "");
    CHECK(s.versionAt("vm-1", 10) == "ubuntu-22.04");
    CHECK(s.versionAt("vm-1", 15) == "ubuntu-22.04");
    CHECK(s.versionAt("vm-1", 20) == "ubuntu-24.04");
    CHECK(s.versionAt("vm-1", 99) == "ubuntu-24.04");
    CHECK(s.versionAt("vm-9", 99) == "");

    s.record("vm-2", "win-2022", 1);
    CHECK(s.versionAt("vm-2", 1) == "win-2022");
    CHECK(s.versionAt("vm-1", 1) == "");  // VMs independent
}

void outOfOrderTests() {  // Follow-up F1
    VmVersionStore s;
    s.record("vm-1", "v3", 30);
    s.record("vm-1", "v1", 10);
    s.record("vm-1", "v2", 20);
    CHECK(s.versionAt("vm-1", 25) == "v2");
    CHECK(s.versionAt("vm-1", 10) == "v1");
    s.record("vm-1", "v2-hotfix", 20);  // same timestamp, later call wins
    CHECK(s.versionAt("vm-1", 29) == "v2-hotfix");
}

int main() {
    baseTests();
    outOfOrderTests();
    cout << g_pass << " passed, " << g_fail << " failed\n";
    return g_fail ? 1 : 0;
}
