#include "httplib.h"

#include <iostream>
#include <chrono>
#include <cstdlib>
#include <algorithm>
#include<vector>
using namespace std;
using namespace httplib;
using namespace std::chrono;

void selectionsort (vector <int> &arr) {
    for (int i =0 ;i<arr.size()-1;++i) {
        int minIDX=i; 
            for (int j=i+1;j<arr.size();++j) 
                if ( arr[j]<arr[minIDX] ) {
         minIDX=j; 
         swap (arr[i],arr[minIDX]); }}}

         void bubblesort ( vector <int> & arr){
            for ( int i =0 ;i<arr.size(); i++) {
                for ( int j = 0 ;j<arr.size()-1;++j) {
                    if (arr[j]>arr[j+1]) {
                        std::swap (arr[j], arr[j+1] ); }}}}


                        void insertionsort(vector <int> &arr) {
                            
                                for ( int i=1 ; i<arr.size(); i++) {
                                int key=arr[i];
                                int j = i-1 ;
                                while (j>0 && arr[j]>key) {
                                    arr[j+1]=arr[j]; j--; }
                                    arr[j+1]=key; }}

                                    void quicksort ( vector <int> &arr, int left , int right) {
                             if (left>=right) return; 
                             int pivot = arr[right]; 
                             int i = left ; 
                             for ( int j= left ; j<right; j++) {
                                if (arr[j]<pivot) {


                                std::swap(arr[i], arr[j]);
                                i++ ;}} 
                                std::swap (arr[i], arr[right]);
                                quicksort(arr, left, i-1);
                                quicksort(arr, i+1, right);}

                                int main() { 
                                    Server svr;
                                 
                                    svr.set_post_routing_handler([](const auto& req, auto& res) {
                                        res.set_header("Access-Control-Allow-Origin", "http://localhost:3000");
                                        res.set_header("Access-Control-Allow-Methods", "GET, POST, OPTIONS");
                                        res.set_header("Access-Control-Allow-Headers", "Content-Type");
                                    });

                                    svr.Get("/benchmark" , [] (const Request & req , Response &res){
                                         int SIZE=2000;
                                        if (req.has_param("size")) {
                                            SIZE = stoi(req.get_param_value("size"));
                                            if (SIZE <100) SIZE =100;
                                            if (SIZE>100000) SIZE =100000;}
                                        vector <int> original (SIZE) ; 
                                        for ( int i =0 ;i<SIZE; i++) 
                                        original [i]=rand() %10000;

                                        auto measure =  [&] (auto func) {
                                            vector <int> arr =original ;
                                            auto start =high_resolution_clock ::now() ;
                                            func(arr);
                                            auto end =high_resolution_clock::now();
                                            return duration_cast<microseconds> ( end-start).count();
                                        };
                                        long long selection = measure (selectionsort);
                                        long long bubble = measure (bubblesort);
                                        long long insertion =measure(insertionsort);

                                        vector<int> quickArr = original;
                                        auto start = high_resolution_clock::now();
                                        quicksort(quickArr, 0 , quickArr.size()-1);
                                        auto end = high_resolution_clock::now();
                                        long long quick = duration_cast <microseconds>(end-start).count();
                                        string json = "[";
                                        json += "{\"name\":\"Selection Sorti\" , \"time\":" + to_string(selection)+ "},";
                                        json += "{\"name\":\"Bubble sorti\" , \"time\":" +to_string(bubble) + "}, ";
                                        json+= "{\"name\":\"Insertion sorti\", \"time\":" +to_string(insertion) +"}, ";
                                        json+= "{\"name\":\"QuickSort sorti\", \"time\":" +to_string(quick) + "}";
                                        json+="]";
                                        res.set_content(json, "application/json");
                                    });
                                    svr.listen ("0.0.0.0", 5000); }

                        

                                



