#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <cmath>
#include <cctype>
#include <chrono>

#ifdef _WIN32
#include <windows.h>
#endif


using namespace std;
using namespace std::chrono;


struct Document {
    int id;
    string title;
    string content;
    int total_words;
};

struct Posting {
    int doc_id;
    double term_frequency;
};

struct SearchResult {
    int doc_id;
    double score;
};

class SearchEngine {

private:
    unordered_map<int, Document> document_store;
    unordered_map<string, vector<Posting>> inverted_index;

    vector<string> tokenize(const string& text) {

        vector<string> tokens;

        string current_word = "";

        for (char c : text) {
            unsigned char uc = static_cast<unsigned char>(c);

            if (isalnum(uc) || uc > 127) {
                current_word += tolower(uc);
            } else {
                if (!current_word.empty()) {
                    tokens.push_back(current_word);
                    current_word = "";
                }
            }
        }
        if (!current_word.empty()) tokens.push_back(current_word);
        return tokens;
    }

public:

    void addDocument(int id, string title, string content) {

        vector<string> words = tokenize(content);

        int total_words = words.size();

        document_store[id] = {id, title, content, total_words};

        unordered_map<string, int> word_counts;
        for (const string& word : words) {
            word_counts[word]++;
        }

        for (const auto& pair : word_counts) {
            string word = pair.first;
            int count = pair.second;
            double tf = (double)count / total_words;

            inverted_index[word].push_back({id, tf});
        }
    }

    vector<SearchResult> search(const string& query) {

        vector<string> query_words = tokenize(query);
        unordered_map<int, double> doc_scores;

        int total_docs = document_store.size();

        for (const string& word : query_words) {

            auto it = inverted_index.find(word);
            if (it == inverted_index.end()) continue;

            const vector<Posting>& postings = it->second;


            double idf = log((double)total_docs / postings.size());


            for (const Posting& p : postings) {
                doc_scores[p.doc_id] += p.term_frequency * idf;
            }
        }

        vector<SearchResult> results;
        results.reserve(doc_scores.size());

        for (const auto& pair : doc_scores) {
            results.push_back({pair.first, pair.second});
        }

        sort(results.begin(), results.end(), [](const SearchResult& a, const SearchResult& b) {
            return a.score > b.score;
        });

        return results;
    }

    void printResults(const vector<SearchResult>& results, double time_taken_ms) {

        cout << "\n[=========================================]\n";
        if(results.empty()){
            cout << "لم يتم العثور على نتائج (الوقت: " << time_taken_ms << " ms)\n";
            return;
        }
        cout << "تم العثور على " << results.size() << " نتائج في (" << time_taken_ms << " ملي ثانية):\n\n";

        int rank = 1;
        for (const auto& res : results) {
            string title = document_store[res.doc_id].title;

            cout << rank++ << ". " << title << "\n";
            cout << "   [السكور: " << res.score << "]\n";
        }
        cout << "[=========================================]\n";

    }


};

int main() {

    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    SearchEngine engine;

    cout << " تجهيز البيانات\n";

    engine.addDocument(1, "تعلم لغة C++ الاحترافية", "لغة سي بلس بلس هي لغة برمجة قوية جدا، تستخدم في بناء محركات الألعاب القوية وأنظمة التشغيل السريعة جدا.");
    engine.addDocument(2, "أساسيات هندسة البرمجيات", "البرمجة هي لغة المستقبل. يجب على الجميع تعلم أساسيات البرمجة وخوارزميات البحث لفهم التكنولوجيا.");
    engine.addDocument(3, "مقارنة الأداء: بايثون ضد C++", "بايثون لغة سهلة جدا في البرمجة، لكن سي بلس بلس تتفوق باكتساح في السرعة، إدارة الذاكرة، وبناء محركات البحث.");
    engine.addDocument(4, "كيف تصنع محرك بحث مثل جوجل", "جوجل لصناعة محرك بحث قوي جدا، تحتاج إلى فهم هياكل البيانات المتقدمة مثل الفهرس العكسي وخوارزميات الترتيب السريعة.");
    engine.addDocument(5, "إدارة الذاكرة في C++", "التحكم اليدوي في الذاكرة في سي بلس بلس يجعلها اللغة الأقوى لبناء أنظمة سريعة جدا وعالية الأداء.");
    engine.addDocument(6, "أهمية هياكل البيانات", "هياكل البيانات زي الهاش ماب والـ Arrays بتفرق جدا في أداء أي كود، خصوصا في هندسة البرمجيات السريعة.");
    engine.addDocument(7, "مستقبل الذكاء الاصطناعي", "الذكاء الاصطناعي بيغير شكل التكنولوجيا. لغات زي بايثون وسي بلس بلس أساسية في بناء نماذج الذكاء الاصطناعي.");
    engine.addDocument(8, "الفرق بين الـ Frontend والـ Backend", "الفرونت إند هو واجهة المستخدم، بينما الباك إند هو المخ اللي بيشغل قواعد البيانات ومحركات البحث على السيرفرات.");
    engine.addDocument(9, "أسرار محركات الألعاب", "محركات الألعاب زي Unreal Engine بتعتمد بشكل كلي على سي بلس بلس عشان توصل لأعلى أداء وسرعة في عرض الرسومات.");
    engine.addDocument(10, "خوارزميات الترتيب السريعة", "خوارزميات زي الـ Quick Sort والـ Merge Sort تعتبر أساسية في تنظيم البيانات بسرعة داخل أي سيستم ضخم.");


    cout << "المحرك جاهز للاستخدام.\n";

    string query = "";
    cout<<"ادخل كلمة البحث" << endl;
    cin >> query;

    cout << "\nجاري البحث عن: \"" << query << "\" ...\n";

    auto start = high_resolution_clock::now();

    vector<SearchResult> results = engine.search(query);

    auto stop = high_resolution_clock::now();
    duration<double, std::milli> time_taken = stop - start;

    engine.printResults(results, time_taken.count());

    return 0;
}