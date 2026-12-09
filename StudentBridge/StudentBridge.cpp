#include "StudentBridge.h"
#include <string>
using namespace std;

// نضمّن الكود الأصلي (Native) فقط داخل managed off
#pragma managed(push, off)
#include "StudentManager.h"
#pragma managed(pop)

namespace StudentBridge {

    // Helpers
    char* Bridge::ToChars(String^ str) {
        return (char*)(void*)Marshal::StringToHGlobalAnsi(str);
    }

    void Bridge::FreeChars(char* ptr) {
        Marshal::FreeHGlobal((IntPtr)ptr);
    }

    // Constructor / Destructor
    Bridge::Bridge() {
        _manager = new StudentManager();
    }

    Bridge::~Bridge() {
        this->!Bridge();
    }

    Bridge::!Bridge() {
        if (_manager) {
            delete _manager;
            _manager = nullptr;
        }
    }

    // إضافة طالب
    void Bridge::AddStudent(int id, String^ name, String^ major, double gpa) {
        char* n = ToChars(name);
        char* m = ToChars(major);

        Student s;
        s.id = id;
        s.gpa = gpa;
        s.name = n;
        s.major = m;

        if (!_manager->addStudent(s)) {
            FreeChars(n);
            FreeChars(m);
            throw gcnew Exception("Duplicate ID / رقم الطالب موجود مسبقاً");
        }

        FreeChars(n);
        FreeChars(m);
    }

    bool Bridge::UpdateStudent(int id, String^ n, String^ m, double gpa) {
        char* cN = ToChars(n);
        char* cM = ToChars(m);

        bool res = _manager->updateStudent(id, cN, cM, gpa);

        FreeChars(cN);
        FreeChars(cM);
        return res;
    }

    bool Bridge::DeleteStudent(int id) {
        return _manager->deleteStudent(id);
    }

    bool Bridge::UndoLastAction() {
        return _manager->undoLastOperation();
    }

    // جلب جميع الطلاب
    List<String^>^ Bridge::GetAllStudents() {
        List<String^>^ l = gcnew List<String^>();
        int c = 0;
        Student* a = _manager->getAllStudents(c);

        if (a) {
            for (int i = 0; i < c; i++) {
                l->Add(String::Format(
                    "{0}|{1}|{2}|{3}",
                    a[i].id,
                    gcnew String(a[i].name.c_str()),
                    gcnew String(a[i].major.c_str()),
                    a[i].gpa
                ));
            }
            delete[] a;
        }
        return l;
    }

    int Bridge::SequentialSearch(int id) {
        return _manager->searchByIdSequential(id);
    }

    int Bridge::BinarySearch(int id) {
        return _manager->searchByIdBinary(id);
    }

    // الفرز
    List<String^>^ Bridge::SortStudents(bool byId) {
        List<String^>^ l = gcnew List<String^>();
        int c = 0;

        Student* a = byId
            ? _manager->sortByIdSelection(c)
            : _manager->sortByGpaQuick(c);

        if (a) {
            for (int i = 0; i < c; i++) {
                l->Add(String::Format(
                    "{0}|{1}|{2}|{3}",
                    a[i].id,
                    gcnew String(a[i].name.c_str()),
                    gcnew String(a[i].major.c_str()),
                    a[i].gpa
                ));
            }
            delete[] a;
        }
        return l;
    }

    // الطابور
    void Bridge::EnqueueStudent(int id, String^ r) {
        char* cR = ToChars(r);
        _manager->enqueueStudent(id, cR);
        FreeChars(cR);
    }

    bool Bridge::DequeueStudent([Out] int% id, [Out] String^% r) {
        QueueEntry q;
        if (_manager->dequeueStudent(q)) {
            id = q.id;
            r = gcnew String(q.reason.c_str());
            return true;
        }
        return false;
    }

    List<String^>^ Bridge::GetQueueSnapshot() {
        List<String^>^ l = gcnew List<String^>();
        int c = 0;
        QueueEntry* a = _manager->getQueueSnapshot(c);

        if (a) {
            for (int i = 0; i < c; i++) {
                l->Add(String::Format(
                    "{0} - {1}",
                    a[i].id,
                    gcnew String(a[i].reason.c_str())
                ));
            }
            delete[] a;
        }
        return l;
    }

    // الجراف
    void Bridge::AddPrerequisite(String^ c, String^ p) {
        char* c1 = ToChars(c);
        char* c2 = ToChars(p);

        _manager->addCoursePrerequisite(c1, c2);

        FreeChars(c1);
        FreeChars(c2);
    }

    List<String^>^ Bridge::GetPrerequisites(String^ c) {
        List<String^>^ l = gcnew List<String^>();

        char* cc = ToChars(c);
        PrereqNode* h = _manager->getCoursePrerequisites(cc);
        while (h) {
            l->Add(gcnew String(h->courseCode.c_str()));
            h = h->next;
        }
        FreeChars(cc);
        return l;
    }

    // السجل
    List<String^>^ Bridge::GetHistory() {
        List<String^>^ l = gcnew List<String^>();
        int c = 0;

        std::string* logs = _manager->getHistory(c);
        if (logs) {
            for (int i = 0; i < c; i++) {
                l->Add(gcnew String(logs[i].c_str()));
            }
            delete[] logs;
        }
        return l;
    }

}
