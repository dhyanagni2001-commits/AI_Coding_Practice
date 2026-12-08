#include <list>
#include <unordered_map>
using namespace std;
class LRUCache{
    private: 
        int capacity;
        list<pair<int,int>> lru;
        unordered_map<int, list<pair<int,int>>::iterator> mp;

    public:
    LRUCache(int capacity) {
        this->capacity = capacity;
    }

    int get(int key){
        if(mp.find(key) == mp.end()){
            return -1;
        }
        else{
            lru.splice(lru.begin(), lru, mp[key]); // moves the item to front of the list
            return mp[key]->second;
        }
    }

    void put(int key,int value){
        if(capacity <=0 ){
            return;
        }
        if(mp.find(key) != mp.end()){
            lru.splice(lru.begin(), lru, mp[key]); // moves the item to front of the list
            mp[key]->second = value; // update the value
        }
        else{
            if(lru.size() == capacity){
                int last_key = lru.back().first;
                lru.pop_back(); // remove the least recently used item
                mp.erase(last_key); // remove it from the map
            }
            lru.push_front(make_pair(key,value)); // add new item to front of the list
            mp[key] = lru.begin(); // update the map with new iterator
        }

    }


};