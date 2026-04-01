
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <ctime>
#include <iomanip>
#include <algorithm>
#include <stdexcept>
using namespace std;
struct Date {
    int day, month, year;
    Date() : day(1), month(1), year(2024) {}
    Date(int d, int m, int y) : day(d), month(m), year(y) {}

    string toString() const {
        return to_string(day) + "/" + to_string(month) + "/" + to_string(year);
    }

    bool operator<(const Date& other) const {
        if (year != other.year) return year < other.year;
        if (month != other.month) return month < other.month;
        return day < other.day;
    }

    bool operator<=(const Date& other) const {
        return !(other < *this);
    }
};
enum class RoomType {
    SINGLE,
    DOUBLE,
    TRIPLE,
    DORMITORY
};

string roomTypeToString(RoomType rt) {
    switch (rt) {
        case RoomType::SINGLE:    return "SINGLE";
        case RoomType::DOUBLE:    return "DOUBLE";
        case RoomType::TRIPLE:    return "TRIPLE";
        case RoomType::DORMITORY: return "DORMITORY";
        default:                  return "UNKNOWN";
    }
}

enum class FeeStatus {
    PAID,
    PENDING,
    OVERDUE
};

string feeStatusToString(FeeStatus fs) {
    switch (fs) {
        case FeeStatus::PAID:    return "PAID";
        case FeeStatus::PENDING: return "PENDING";
        case FeeStatus::OVERDUE: return "OVERDUE";
        default:                 return "UNKNOWN";
    }
}

enum class RoomStatus {
    AVAILABLE,
    OCCUPIED,
    MAINTENANCE
};

string roomStatusToString(RoomStatus rs) {
    switch (rs) {
        case RoomStatus::AVAILABLE:   return "AVAILABLE";
        case RoomStatus::OCCUPIED:    return "OCCUPIED";
        case RoomStatus::MAINTENANCE: return "MAINTENANCE";
        default:                      return "UNKNOWN";
    }
}

enum class StaffRole {
    COOK,
    GUARD,
    CLEANER,
    MAINTENANCE_STAFF,
    ADMIN
};

string staffRoleToString(StaffRole sr) {
    switch (sr) {
        case StaffRole::COOK:               return "COOK";
        case StaffRole::GUARD:              return "GUARD";
        case StaffRole::CLEANER:            return "CLEANER";
        case StaffRole::MAINTENANCE_STAFF:  return "MAINTENANCE_STAFF";
        case StaffRole::ADMIN:              return "ADMIN";
        default:                            return "UNKNOWN";
    }
}
class Receipt;
class Notice;
class Report;
class Receipt {
private:
    string receiptId;
    double amount;
    Date   date;
    string paymentMode;
public:
    Receipt() : amount(0.0) {}
    Receipt(const string& id, double amt, const Date& d, const string& mode)
        : receiptId(id), amount(amt), date(d), paymentMode(mode) {}

    void print() const {
        cout << "======= RECEIPT =======" << endl;
        cout << "Receipt ID   : " << receiptId   << endl;
        cout << "Amount       : Rs. " << fixed << setprecision(2) << amount << endl;
        cout << "Date         : " << date.toString() << endl;
        cout << "Payment Mode : " << paymentMode     << endl;
        cout << "=======================" << endl;
    }

    string getDetails() const {
        return "Receipt[" + receiptId + "] Rs." + to_string(amount) + " on " + date.toString();
    }

    // Getters
    string getReceiptId()  const { return receiptId;    }
    double getAmount()     const { return amount;       }
    Date   getDate()       const { return date;         }
    string getPaymentMode()const { return paymentMode;  }
};
class Notice {
private:
    string noticeId;
    string title;
    string content;
    Date   postedDate;
    Date   expiryDate;
    bool   expired;

public:
    Notice() : expired(false) {}
    Notice(const string& id, const string& t, const string& c,
           const Date& posted, const Date& expiry)
        : noticeId(id), title(t), content(c),
          postedDate(posted), expiryDate(expiry), expired(false) {}

    void publish() {
        expired = false;
        cout << "[NOTICE PUBLISHED] " << title << " (ID: " << noticeId << ")" << endl;
    }

    void expire() {
        expired = true;
        cout << "[NOTICE EXPIRED] " << title << endl;
    }

    vector<string> getAudience() const {
        return {"All Students", "All Wardens"};
    }

    void display() const {
        cout << "--- Notice ---" << endl;
        cout << "ID      : " << noticeId      << endl;
        cout << "Title   : " << title         << endl;
        cout << "Content : " << content       << endl;
        cout << "Posted  : " << postedDate.toString() << endl;
        cout << "Expiry  : " << expiryDate.toString() << endl;
        cout << "Status  : " << (expired ? "EXPIRED" : "ACTIVE") << endl;
    }

    string getNoticeId() const { return noticeId; }
    string getTitle()    const { return title;    }
    bool   isExpired()   const { return expired;  }
};
class Report {
private:
    string reportId;
    string content;
    Date   generatedDate;

public:
    Report() {}
    Report(const string& id, const string& c, const Date& d)
        : reportId(id), content(c), generatedDate(d) {}

    void display() const {
        cout << "=== REPORT [" << reportId << "] ===" << endl;
        cout << "Date    : " << generatedDate.toString() << endl;
        cout << "Content : " << content << endl;
    }
};
class Person {
protected:
    string personId;
    string name;
    string age;
    string phone;
    string email;
    string address;

public:
    Person() {}
    Person(const string& id, const string& nm, const string& ag,
           const string& ph, const string& em, const string& addr)
        : personId(id), name(nm), age(ag), phone(ph), email(em), address(addr) {}

    virtual ~Person() {}

   
    virtual string getPersonId() const = 0;

    virtual void updateProfile(const string& newPhone, const string& newAddress) {
        phone   = newPhone;
        address = newAddress;
        cout << "[PROFILE UPDATED] " << name << endl;
    }

    virtual string getContactInfo() const {
        return "Phone: " + phone + " | Email: " + email;
    }
    string getName()    const { return name;    }
    string getPhone()   const { return phone;   }
    string getEmail()   const { return email;   }
    string getAddress() const { return address; }

    virtual void display() const {
        cout << "Person ID : " << personId << endl;
        cout << "Name      : " << name     << endl;
        cout << "Phone     : " << phone    << endl;
        cout << "Email     : " << email    << endl;
        cout << "Address   : " << address  << endl;
    }
};
class Room {
private:
    string     roomId;
    string     roomNumber;
    RoomType   type;
    int        capacity;
    int        availableSeats;
    int        floor;
    RoomStatus status;

public:
    Room() : type(RoomType::SINGLE), capacity(1), availableSeats(1), floor(1), status(RoomStatus::AVAILABLE) {}
    Room(const string& id, const string& num, RoomType rt, int cap, int fl)
        : roomId(id), roomNumber(num), type(rt), capacity(cap),
          availableSeats(cap), floor(fl), status(RoomStatus::AVAILABLE) {}

    bool isAvailable() const {
        return status == RoomStatus::AVAILABLE && availableSeats > 0;
    }

    void allocate() {
        if (!isAvailable())
            throw runtime_error("Room " + roomNumber + " is not available.");
        --availableSeats;
        if (availableSeats == 0)
            status = RoomStatus::OCCUPIED;
        cout << "[ROOM ALLOCATED] Room " << roomNumber << endl;
    }

    void vacate() {
        ++availableSeats;
        if (availableSeats > 0 && status == RoomStatus::OCCUPIED)
            status = RoomStatus::AVAILABLE;
        cout << "[ROOM VACATED] Room " << roomNumber << endl;
    }

    void display() const {
        cout << "Room ID        : " << roomId                      << endl;
        cout << "Room Number    : " << roomNumber                  << endl;
        cout << "Type           : " << roomTypeToString(type)      << endl;
        cout << "Capacity       : " << capacity                    << endl;
        cout << "Available Seats: " << availableSeats              << endl;
        cout << "Floor          : " << floor                       << endl;
        cout << "Status         : " << roomStatusToString(status)  << endl;
    }
    string     getRoomId()         const { return roomId;       }
    string     getRoomNumber()     const { return roomNumber;   }
    RoomType   getType()           const { return type;         }
    int        getCapacity()       const { return capacity;     }
    int        getAvailableSeats() const { return availableSeats; }
    int        getFloor()          const { return floor;        }
    RoomStatus getStatus()         const { return status;       }
    void       setStatus(RoomStatus s)   { status = s;          }
};
class Allotment {
private:
    string allotmentId;
    string studentId;
    string roomId;
    Date   startDate;
    Date   endDate;
    string status;   // "PENDING", "APPROVED", "CANCELLED"

public:
    Allotment() : status("PENDING") {}
    Allotment(const string& aId, const string& sId, const string& rId,
              const Date& start, const Date& end)
        : allotmentId(aId), studentId(sId), roomId(rId),
          startDate(start), endDate(end), status("PENDING") {}

    void submit() {
        status = "PENDING";
        cout << "[ALLOTMENT SUBMITTED] ID: " << allotmentId << endl;
    }

    void approve() {
        status = "APPROVED";
        cout << "[ALLOTMENT APPROVED] ID: " << allotmentId << endl;
    }

    void cancel() {
        status = "CANCELLED";
        cout << "[ALLOTMENT CANCELLED] ID: " << allotmentId << endl;
    }

    string getDetails() const {
        return "Allotment[" + allotmentId + "] Student:" + studentId +
               " Room:" + roomId + " Status:" + status;
    }

    void display() const {
        cout << "Allotment ID : " << allotmentId          << endl;
        cout << "Student ID   : " << studentId            << endl;
        cout << "Room ID      : " << roomId               << endl;
        cout << "Start Date   : " << startDate.toString() << endl;
        cout << "End Date     : " << endDate.toString()   << endl;
        cout << "Status       : " << status               << endl;
    }

    // Getters
    string getAllotmentId() const { return allotmentId; }
    string getStudentId()   const { return studentId;   }
    string getRoomId()      const { return roomId;      }
    string getStatus()      const { return status;      }
};
class Fee {
private:
    string    feeId;
    string    studentId;
    string    type;       // "Hostel", "Mess", "Maintenance"
    double    amount;
    Date      dueDate;
    Date      paidDate;
    FeeStatus status;

public:
    Fee() : amount(0.0), status(FeeStatus::PENDING) {}
    Fee(const string& fId, const string& sId, const string& t,
        double amt, const Date& due)
        : feeId(fId), studentId(sId), type(t), amount(amt),
          dueDate(due), status(FeeStatus::PENDING) {}

    Receipt generateReceipt() {
        if (status != FeeStatus::PAID)
            throw runtime_error("Cannot generate receipt: fee not paid.");
        return Receipt("REC-" + feeId, amount, paidDate, "Online");
    }

    void applyPenalty(double penaltyAmt) {
        amount += penaltyAmt;
        status  = FeeStatus::OVERDUE;
        cout << "[PENALTY APPLIED] Fee " << feeId << " | New Amount: Rs." << amount << endl;
    }

    bool checkDue(const Date& today) const {
        return today < dueDate;   // returns true if still within due date
    }

    void payFee(const Date& payDate, const string& /*mode*/) {
        paidDate = payDate;
        status   = FeeStatus::PAID;
        cout << "[FEE PAID] Fee " << feeId << " | Amount: Rs." << amount << endl;
    }

    void display() const {
        cout << "Fee ID     : " << feeId                     << endl;
        cout << "Student ID : " << studentId                 << endl;
        cout << "Type       : " << type                      << endl;
        cout << "Amount     : Rs." << fixed << setprecision(2) << amount << endl;
        cout << "Due Date   : " << dueDate.toString()        << endl;
        cout << "Status     : " << feeStatusToString(status) << endl;
    }

    // Getters
    string    getFeeId()     const { return feeId;     }
    string    getStudentId() const { return studentId; }
    double    getAmount()    const { return amount;    }
    FeeStatus getStatus()    const { return status;    }
    Date      getDueDate()   const { return dueDate;   }
};
class Complaint {
private:
    string complaintId;
    string studentId;
    string description;
    string type;     // "Maintenance", "Mess", "Ragging", etc.
    Date   date;
    string status;   // "OPEN", "RESOLVED", "ESCALATED"

public:
    Complaint() : status("OPEN") {}
    Complaint(const string& cId, const string& sId, const string& desc,
              const string& t, const Date& d)
        : complaintId(cId), studentId(sId), description(desc),
          type(t), date(d), status("OPEN") {}

    void submit() {
        status = "OPEN";
        cout << "[COMPLAINT SUBMITTED] ID: " << complaintId << " | " << type << endl;
    }

    void resolve() {
        status = "RESOLVED";
        cout << "[COMPLAINT RESOLVED] ID: " << complaintId << endl;
    }

    void escalate() {
        status = "ESCALATED";
        cout << "[COMPLAINT ESCALATED] ID: " << complaintId << endl;
    }

    void display() const {
        cout << "Complaint ID : " << complaintId       << endl;
        cout << "Student ID   : " << studentId         << endl;
        cout << "Type         : " << type              << endl;
        cout << "Description  : " << description       << endl;
        cout << "Date         : " << date.toString()   << endl;
        cout << "Status       : " << status            << endl;
    }

    string getComplaintId() const { return complaintId; }
    string getStatus()      const { return status;      }
    string getStudentId()   const { return studentId;   }
};
class Maintenance {
private:
    string requestId;
    string roomId;
    string issue;
    string priority;    // "LOW", "MEDIUM", "HIGH"
    Date   raiseDate;
    Date   resolvedDate;
    string status;      // "OPEN", "ASSIGNED", "RESOLVED"
    string assignedStaffId;

public:
    Maintenance() : status("OPEN") {}
    Maintenance(const string& rId, const string& rmId, const string& iss,
                const string& pri, const Date& raised)
        : requestId(rId), roomId(rmId), issue(iss), priority(pri),
          raiseDate(raised), status("OPEN") {}

    void raise() {
        status = "OPEN";
        cout << "[MAINTENANCE RAISED] " << requestId << " | " << issue << endl;
    }

    void assignStaff(const string& staffId) {
        assignedStaffId = staffId;
        status          = "ASSIGNED";
        cout << "[STAFF ASSIGNED] " << staffId << " -> Maintenance " << requestId << endl;
    }

    void markResolved(const Date& resolveDate) {
        resolvedDate = resolveDate;
        status       = "RESOLVED";
        cout << "[MAINTENANCE RESOLVED] " << requestId << endl;
    }

    void display() const {
        cout << "Request ID       : " << requestId              << endl;
        cout << "Room ID          : " << roomId                 << endl;
        cout << "Issue            : " << issue                  << endl;
        cout << "Priority         : " << priority               << endl;
        cout << "Raised Date      : " << raiseDate.toString()   << endl;
        cout << "Status           : " << status                 << endl;
        if (!assignedStaffId.empty())
            cout << "Assigned Staff   : " << assignedStaffId    << endl;
    }

    string getRequestId() const { return requestId; }
    string getStatus()    const { return status;    }
    string getRoomId()    const { return roomId;    }
};

// ============================================================
//  MESS
// ============================================================
class Mess {
private:
    string messId;
    string hostelId;
    string menuForDay;
    int    capacity;
    string timings;

public:
    Mess() : capacity(0) {}
    Mess(const string& mId, const string& hId, int cap, const string& t)
        : messId(mId), hostelId(hId), capacity(cap), timings(t) {}

    void updateMenu(const string& newMenu) {
        menuForDay = newMenu;
        cout << "[MESS MENU UPDATED] " << messId << ": " << newMenu << endl;
    }

    string getMenuForDay() const { return menuForDay; }

    void recordFeedback(const string& feedback) {
        cout << "[FEEDBACK RECORDED] Mess " << messId << ": " << feedback << endl;
    }

    int getAttendance() const {
        // Placeholder — in a real system, this would query an attendance DB
        return 0;
    }

    void display() const {
        cout << "Mess ID      : " << messId      << endl;
        cout << "Hostel ID    : " << hostelId    << endl;
        cout << "Capacity     : " << capacity    << endl;
        cout << "Timings      : " << timings     << endl;
        cout << "Today's Menu : " << menuForDay  << endl;
    }

    string getMessId()   const { return messId;   }
    string getHostelId() const { return hostelId; }
};

// ============================================================
//  GATE PASS
// ============================================================
class GatePass {
private:
    string passId;
    string studentId;
    Date   outDate;
    Date   inDate;
    string reason;
    bool   approved;

public:
    GatePass() : approved(false) {}
    GatePass(const string& pId, const string& sId, const Date& out,
             const Date& in, const string& rsn)
        : passId(pId), studentId(sId), outDate(out),
          inDate(in), reason(rsn), approved(false) {}

    void requestPass() {
        approved = false;
        cout << "[GATE PASS REQUESTED] ID: " << passId << " by Student: " << studentId << endl;
    }

    bool approvePass() {
        approved = true;
        cout << "[GATE PASS APPROVED] ID: " << passId << endl;
        return approved;
    }

    void generatePass() {
        if (!approved)
            throw runtime_error("Gate pass not approved yet.");
        cout << "==== GATE PASS ====" << endl;
        cout << "Pass ID    : " << passId           << endl;
        cout << "Student ID : " << studentId        << endl;
        cout << "Out Date   : " << outDate.toString()<< endl;
        cout << "In Date    : " << inDate.toString() << endl;
        cout << "Reason     : " << reason            << endl;
        cout << "Status     : APPROVED"              << endl;
        cout << "===================" << endl;
    }

    void display() const {
        cout << "Gate Pass ID : " << passId            << endl;
        cout << "Student ID   : " << studentId         << endl;
        cout << "Out Date     : " << outDate.toString() << endl;
        cout << "In Date      : " << inDate.toString()  << endl;
        cout << "Reason       : " << reason             << endl;
        cout << "Approved     : " << (approved ? "YES" : "NO") << endl;
    }

    string getPassId()     const { return passId;     }
    bool   isApproved()    const { return approved;   }
    string getStudentId()  const { return studentId;  }
};

// ============================================================
//  VISIT LOG (used inside Visitor)
// ============================================================
struct VisitLog {
    string   visitorId;
    string   studentId;
    Date     visitDate;
    string   purpose;
    Date     checkInTime;
    Date     checkOutTime;

    void display() const {
        cout << "Visit: Visitor " << visitorId
             << " -> Student " << studentId
             << " | Date: " << visitDate.toString()
             << " | Purpose: " << purpose << endl;
    }
};

// ============================================================
//  VISITOR
// ============================================================
class Visitor {
private:
    string           visitorId;
    string           name;
    string           relation;
    string           idProof;
    string           purpose;
    vector<VisitLog> visitHistory;

public:
    Visitor() {}
    Visitor(const string& vId, const string& nm, const string& rel,
            const string& id, const string& purp)
        : visitorId(vId), name(nm), relation(rel), idProof(id), purpose(purp) {}

    void checkIn(const string& studentId, const Date& date) {
        VisitLog log;
        log.visitorId  = visitorId;
        log.studentId  = studentId;
        log.visitDate  = date;
        log.purpose    = purpose;
        log.checkInTime = date;
        visitHistory.push_back(log);
        cout << "[VISITOR CHECK-IN] " << name << " visiting " << studentId << endl;
    }

    void checkOut() {
        if (!visitHistory.empty()) {
            cout << "[VISITOR CHECK-OUT] " << name << endl;
        }
    }

    vector<VisitLog> getVisitHistory() const { return visitHistory; }

    void display() const {
        cout << "Visitor ID : " << visitorId << endl;
        cout << "Name       : " << name      << endl;
        cout << "Relation   : " << relation  << endl;
        cout << "Purpose    : " << purpose   << endl;
    }

    string getVisitorId() const { return visitorId; }
    string getName()      const { return name;      }
};

// ============================================================
//  PAYSLIP (used inside Staff)
// ============================================================
struct Payslip {
    string staffId;
    double salary;
    Date   month;
    string status;  // "GENERATED", "PAID"

    void display() const {
        cout << "Payslip: Staff " << staffId
             << " | Salary: Rs." << salary
             << " | Month: " << month.toString()
             << " | " << status << endl;
    }
};

// ============================================================
//  STAFF
// ============================================================
class Staff {
private:
    string    staffId;
    StaffRole role;
    string    name;
    string    department;
    double    salary;
    Date      joiningDate;
    string    shiftTimings;

public:
    Staff() : salary(0.0) {}
    Staff(const string& sId, const string& nm, StaffRole r,
          const string& dept, double sal, const Date& joined, const string& shift)
        : staffId(sId), role(r), name(nm), department(dept),
          salary(sal), joiningDate(joined), shiftTimings(shift) {}

    void attendDuty() {
        cout << "[DUTY ATTENDANCE] Staff " << name << " (" << staffId << ") marked present." << endl;
    }

    Payslip getPayslip() const {
        Payslip p;
        p.staffId = staffId;
        p.salary  = salary;
        p.status  = "GENERATED";
        return p;
    }

    void handleTask(const string& task) {
        cout << "[TASK ASSIGNED] Staff " << name << ": " << task << endl;
    }

    void display() const {
        cout << "Staff ID     : " << staffId                    << endl;
        cout << "Name         : " << name                       << endl;
        cout << "Role         : " << staffRoleToString(role)    << endl;
        cout << "Department   : " << department                 << endl;
        cout << "Salary       : Rs." << salary                  << endl;
        cout << "Joining Date : " << joiningDate.toString()     << endl;
        cout << "Shift        : " << shiftTimings               << endl;
    }

    string    getStaffId()    const { return staffId;   }
    string    getName()       const { return name;      }
    StaffRole getRole()       const { return role;      }
    double    getSalary()     const { return salary;    }
};

// ============================================================
//  HOSTEL  (contains Rooms — Composition)
// ============================================================
class Hostel {
private:
    string       hostelId;
    string       hostelName;
    string       type;         // "Boys", "Girls"
    int          totalRooms;
    string       location;
    vector<Room> rooms;        // Composition: Hostel owns Rooms

public:
    Hostel() : totalRooms(0) {}
    Hostel(const string& hId, const string& hName, const string& t,
           const string& loc)
        : hostelId(hId), hostelName(hName), type(t),
          totalRooms(0), location(loc) {}

    int getTotalRooms() const { return totalRooms; }

    vector<Room*> getAvailableRooms() {
        vector<Room*> available;
        for (auto& room : rooms)
            if (room.isAvailable())
                available.push_back(&room);
        return available;
    }

    void addRoom(const Room& room) {
        rooms.push_back(room);
        ++totalRooms;
        cout << "[ROOM ADDED] " << room.getRoomNumber()
             << " to Hostel " << hostelName << endl;
    }

    void removeRoom(const string& roomId) {
        auto it = find_if(rooms.begin(), rooms.end(),
                          [&](const Room& r){ return r.getRoomId() == roomId; });
        if (it != rooms.end()) {
            cout << "[ROOM REMOVED] " << it->getRoomNumber()
                 << " from Hostel " << hostelName << endl;
            rooms.erase(it);
            --totalRooms;
        } else {
            cout << "[ERROR] Room " << roomId << " not found." << endl;
        }
    }

    Room* findRoom(const string& roomId) {
        for (auto& room : rooms)
            if (room.getRoomId() == roomId)
                return &room;
        return nullptr;
    }

    void display() const {
        cout << "Hostel ID   : " << hostelId   << endl;
        cout << "Name        : " << hostelName << endl;
        cout << "Type        : " << type       << endl;
        cout << "Location    : " << location   << endl;
        cout << "Total Rooms : " << totalRooms << endl;
    }

    void displayRooms() const {
        cout << "\n--- Rooms in " << hostelName << " ---" << endl;
        for (const auto& room : rooms) {
            room.display();
            cout << "--------------------" << endl;
        }
    }

    string getHostelId()   const { return hostelId;   }
    string getHostelName() const { return hostelName; }
    string getType()       const { return type;       }
};

// ============================================================
//  STUDENT  (inherits Person)
// ============================================================
class Student : public Person {
private:
    string rollNumber;
    string department;
    int    year;
    bool   feeStatus;
    string parentContact;

    // Associations (Student owns these objects)
    vector<Allotment>  allotments;
    vector<Fee>        fees;
    vector<Complaint>  complaints;
    vector<GatePass>   gatePasses;

public:
    Student() : year(1), feeStatus(false) {}
    Student(const string& pId, const string& nm, const string& ag,
            const string& ph, const string& em, const string& addr,
            const string& roll, const string& dept, int yr, const string& parentPh)
        : Person(pId, nm, ag, ph, em, addr),
          rollNumber(roll), department(dept), year(yr),
          feeStatus(false), parentContact(parentPh) {}

    // Override pure virtual
    string getPersonId() const override { return personId; }

    // Apply for a room — returns true if application submitted
    bool applyForRoom(const string& hostelId, const string& roomId,
                      const Date& start, const Date& end) {
        string aId = "ALL-" + rollNumber + "-" + roomId;
        Allotment a(aId, personId, roomId, start, end);
        a.submit();
        allotments.push_back(a);
        cout << "[ROOM APPLICATION] Student " << rollNumber
             << " applied for Room " << roomId << endl;
        return true;
    }

    Receipt payFees(const string& feeId, const Date& payDate) {
        for (auto& fee : fees) {
            if (fee.getFeeId() == feeId) {
                fee.payFee(payDate, "Online");
                feeStatus = true;
                return fee.generateReceipt();
            }
        }
        throw runtime_error("Fee ID not found: " + feeId);
    }

    void raiseComplaint(const string& desc, const string& type, const Date& date) {
        string cId = "CMP-" + rollNumber + "-" + to_string(complaints.size() + 1);
        Complaint c(cId, personId, desc, type, date);
        c.submit();
        complaints.push_back(c);
    }

    void addFee(const Fee& fee)           { fees.push_back(fee);         }
    void addGatePass(const GatePass& gp)  { gatePasses.push_back(gp);    }

    void display() const override {
        cout << "\n========== STUDENT ==========\n";
        Person::display();
        cout << "Roll Number    : " << rollNumber    << endl;
        cout << "Department     : " << department    << endl;
        cout << "Year           : " << year          << endl;
        cout << "Fee Status     : " << (feeStatus ? "CLEARED" : "PENDING") << endl;
        cout << "Parent Contact : " << parentContact << endl;
        cout << "=============================\n";
    }

    // Getters
    string getRollNumber()    const { return rollNumber;    }
    string getDepartment()    const { return department;    }
    int    getYear()          const { return year;          }
    bool   getFeeStatus()     const { return feeStatus;     }
    string getParentContact() const { return parentContact; }

    const vector<Allotment>&  getAllotments() const { return allotments;  }
    const vector<Fee>&        getFees()       const { return fees;        }
    const vector<Complaint>&  getComplaints() const { return complaints;  }
    const vector<GatePass>&   getGatePasses() const { return gatePasses;  }
};

// ============================================================
//  WARDEN  (inherits Person)
// ============================================================
class Warden : public Person {
private:
    string wardenId;
    string hostelAssigned;
    string shift;
    int    experience;

    vector<Notice> notices;

public:
    Warden() : experience(0) {}
    Warden(const string& pId, const string& nm, const string& ag,
           const string& ph, const string& em, const string& addr,
           const string& wId, const string& hostel, const string& shft, int exp)
        : Person(pId, nm, ag, ph, em, addr),
          wardenId(wId), hostelAssigned(hostel), shift(shft), experience(exp) {}

    string getPersonId() const override { return personId; }

    void approveAllotment(Allotment& a) {
        a.approve();
        cout << "[WARDEN " << wardenId << "] Approved allotment: " << a.getAllotmentId() << endl;
    }

    Notice issueNotice(const string& title, const string& content,
                       const Date& posted, const Date& expiry) {
        string nId = "NOT-" + wardenId + "-" + to_string(notices.size() + 1);
        Notice n(nId, title, content, posted, expiry);
        n.publish();
        notices.push_back(n);
        return n;
    }

    void resolveComplaint(Complaint& c) {
        c.resolve();
        cout << "[WARDEN " << wardenId << "] Resolved complaint: " << c.getComplaintId() << endl;
    }

    Report generateReport() const {
        string content = "Hostel: " + hostelAssigned + " | Warden: " + name +
                         " | Shift: " + shift + " | Experience: " + to_string(experience) + " yrs";
        return Report("RPT-" + wardenId, content, Date(1, 1, 2024));
    }

    void display() const override {
        cout << "\n========== WARDEN ==========\n";
        Person::display();
        cout << "Warden ID      : " << wardenId        << endl;
        cout << "Hostel Assigned: " << hostelAssigned  << endl;
        cout << "Shift          : " << shift            << endl;
        cout << "Experience     : " << experience << " years" << endl;
        cout << "============================\n";
    }

    string getWardenId()       const { return wardenId;        }
    string getHostelAssigned() const { return hostelAssigned;  }
    string getShift()          const { return shift;           }
    int    getExperience()     const { return experience;      }
};

// ============================================================
//  HOSTEL MANAGEMENT SYSTEM  (Main Controller)
// ============================================================
class HostelManagementSystem {
private:
    vector<Hostel>   hostels;
    vector<Student>  students;
    vector<Warden>   wardens;
    vector<Staff>    staffList;
    vector<Visitor>  visitors;
    vector<Maintenance> maintenanceRequests;

public:
    // ---- Registration ----
    void registerStudent(const Student& s) {
        students.push_back(s);
        cout << "[SYSTEM] Student registered: " << s.getName()
             << " (" << s.getRollNumber() << ")" << endl;
    }

    void registerWarden(const Warden& w) {
        wardens.push_back(w);
        cout << "[SYSTEM] Warden registered: " << w.getName()
             << " (" << w.getWardenId() << ")" << endl;
    }

    void addHostel(const Hostel& h) {
        hostels.push_back(h);
        cout << "[SYSTEM] Hostel added: " << h.getHostelName() << endl;
    }

    void addStaff(const Staff& s) {
        staffList.push_back(s);
        cout << "[SYSTEM] Staff added: " << s.getName() << endl;
    }

    void logVisitor(const Visitor& v) {
        visitors.push_back(v);
        cout << "[SYSTEM] Visitor logged: " << v.getName() << endl;
    }

    void addMaintenanceRequest(const Maintenance& m) {
        maintenanceRequests.push_back(m);
    }

    // ---- Lookup ----
    Student* findStudent(const string& rollNumber) {
        for (auto& s : students)
            if (s.getRollNumber() == rollNumber)
                return &s;
        return nullptr;
    }

    Warden* findWarden(const string& wardenId) {
        for (auto& w : wardens)
            if (w.getWardenId() == wardenId)
                return &w;
        return nullptr;
    }

    Hostel* findHostel(const string& hostelId) {
        for (auto& h : hostels)
            if (h.getHostelId() == hostelId)
                return &h;
        return nullptr;
    }

    // ---- Reports ----
    void displayAllStudents() const {
        cout << "\n====== ALL STUDENTS ======\n";
        for (const auto& s : students)
            s.display();
    }

    void displayAllHostels() const {
        cout << "\n====== ALL HOSTELS ======\n";
        for (const auto& h : hostels) {
            h.display();
            cout << "-------------------------\n";
        }
    }

    void displayAllStaff() const {
        cout << "\n====== ALL STAFF ======\n";
        for (const auto& s : staffList) {
            s.display();
            cout << "----------------------\n";
        }
    }

    void displayMaintenanceRequests() const {
        cout << "\n====== MAINTENANCE REQUESTS ======\n";
        for (const auto& m : maintenanceRequests) {
            m.display();
            cout << "----------------------------------\n";
        }
    }
};
string inputLine(const string& prompt) {
    string val;
    cout << prompt;
    if (cin.peek() == '\n') cin.ignore();
    getline(cin, val);
    return val;
}

string inputWord(const string& prompt) {
    string val;
    cout << prompt;
    cin >> val;
    return val;
}

int inputInt(const string& prompt) {
    int val;
    cout << prompt;
    cin >> val;
    return val;
}

double inputDouble(const string& prompt) {
    double val;
    cout << prompt;
    cin >> val;
    return val;
}

Date inputDate(const string& prompt) {
    int d, m, y;
    cout << prompt << " (DD MM YYYY): ";
    cin >> d >> m >> y;
    return Date(d, m, y);
}

RoomType selectRoomType() {
    cout << "  Room Type: 1=SINGLE  2=DOUBLE  3=TRIPLE  4=DORMITORY" << endl;
    int ch = inputInt("  Choice: ");
    switch (ch) {
        case 1: return RoomType::SINGLE;
        case 2: return RoomType::DOUBLE;
        case 3: return RoomType::TRIPLE;
        case 4: return RoomType::DORMITORY;
        default:
            cout << "  Invalid choice, defaulting to SINGLE." << endl;
            return RoomType::SINGLE;
    }
}

StaffRole selectStaffRole() {
    cout << "  Role: 1=COOK  2=GUARD  3=CLEANER  4=MAINTENANCE_STAFF  5=ADMIN" << endl;
    int ch = inputInt("  Choice: ");
    switch (ch) {
        case 1: return StaffRole::COOK;
        case 2: return StaffRole::GUARD;
        case 3: return StaffRole::CLEANER;
        case 4: return StaffRole::MAINTENANCE_STAFF;
        case 5: return StaffRole::ADMIN;
        default:
            cout << "  Invalid choice, defaulting to ADMIN." << endl;
            return StaffRole::ADMIN;
    }
}

void printDivider(const string& title = "") {
    cout << "\n============================================" << endl;
    if (!title.empty())
        cout << "  " << title << endl;
    cout << "============================================" << endl;
}

// ============================================================
//  MENU HANDLERS
// ============================================================

void menuAddHostel(HostelManagementSystem& hms) {
    printDivider("ADD HOSTEL");
    string hId   = inputWord("Hostel ID      : ");
    string hName = inputLine("Hostel Name    : ");
    string hType = inputLine("Type (Boys/Girls): ");
    string hLoc  = inputLine("Location       : ");

    Hostel hostel(hId, hName, hType, hLoc);

    int numRooms = inputInt("How many rooms to add? : ");
    for (int i = 0; i < numRooms; i++) {
        cout << "\n  -- Room " << (i + 1) << " --" << endl;
        string rId  = inputWord("  Room ID     : ");
        string rNum = inputWord("  Room Number : ");
        RoomType rt = selectRoomType();
        int cap     = inputInt("  Capacity    : ");
        int fl      = inputInt("  Floor       : ");
        hostel.addRoom(Room(rId, rNum, rt, cap, fl));
    }

    hms.addHostel(hostel);
}

void menuRegisterStudent(HostelManagementSystem& hms) {
    printDivider("REGISTER STUDENT");
    string pId   = inputWord("Person ID      : ");
    string name  = inputLine("Name           : ");
    string age   = inputWord("Age            : ");
    string phone = inputWord("Phone          : ");
    string email = inputWord("Email          : ");
    string addr  = inputLine("Address        : ");
    string roll  = inputWord("Roll Number    : ");
    string dept  = inputWord("Department     : ");
    int    yr    = inputInt ("Year           : ");
    string pCont = inputWord("Parent Contact : ");

    Student s(pId, name, age, phone, email, addr, roll, dept, yr, pCont);
    hms.registerStudent(s);
}

void menuRegisterWarden(HostelManagementSystem& hms) {
    printDivider("REGISTER WARDEN");
    string pId    = inputWord("Person ID        : ");
    string name   = inputLine("Name             : ");
    string age    = inputWord("Age              : ");
    string phone  = inputWord("Phone            : ");
    string email  = inputWord("Email            : ");
    string addr   = inputLine("Address          : ");
    string wId    = inputWord("Warden ID        : ");
    string hostel = inputWord("Hostel Assigned  : ");
    string shift  = inputWord("Shift (Day/Night): ");
    int    exp    = inputInt ("Experience (yrs) : ");

    Warden w(pId, name, age, phone, email, addr, wId, hostel, shift, exp);
    hms.registerWarden(w);
}

void menuAddStaff(HostelManagementSystem& hms) {
    printDivider("ADD STAFF");
    string sId   = inputWord("Staff ID    : ");
    string name  = inputLine("Name        : ");
    StaffRole r  = selectStaffRole();
    string dept  = inputLine("Department  : ");
    double sal   = inputDouble("Salary (Rs) : ");
    Date   join  = inputDate("Joining Date");
    string shift = inputLine("Shift Timings: ");

    Staff s(sId, name, r, dept, sal, join, shift);
    hms.addStaff(s);
}

void menuApplyForRoom(HostelManagementSystem& hms) {
    printDivider("APPLY FOR ROOM");
    string roll   = inputWord("Student Roll Number : ");
    string hostelId = inputWord("Hostel ID           : ");
    string roomId   = inputWord("Room ID             : ");
    Date   start    = inputDate("Start Date");
    Date   end      = inputDate("End Date  ");

    Student* student = hms.findStudent(roll);
    if (!student) { cout << "[ERROR] Student not found." << endl; return; }

    Hostel* hostel = hms.findHostel(hostelId);
    if (!hostel)  { cout << "[ERROR] Hostel not found."  << endl; return; }

    Room* room = hostel->findRoom(roomId);
    if (!room)    { cout << "[ERROR] Room not found."    << endl; return; }

    if (!room->isAvailable()) { cout << "[ERROR] Room is not available." << endl; return; }

    student->applyForRoom(hostelId, roomId, start, end);
    room->allocate();

    // Auto-approve with first available warden
    string wardId = inputWord("Warden ID to approve: ");
    Warden* warden = hms.findWarden(wardId);
    if (warden) {
        Allotment tempAllot("ALL-" + roll + "-" + roomId,
                            student->getPersonId(), roomId, start, end);
        warden->approveAllotment(tempAllot);
    } else {
        cout << "[INFO] Warden not found, allotment left as PENDING." << endl;
    }
}

void menuPayFee(HostelManagementSystem& hms) {
    printDivider("FEE PAYMENT");
    string roll   = inputWord("Student Roll Number : ");
    Student* s = hms.findStudent(roll);
    if (!s) { cout << "[ERROR] Student not found." << endl; return; }

    string feeId  = inputWord("Fee ID       : ");
    string fType  = inputLine("Fee Type     : ");
    double amt    = inputDouble("Amount (Rs)  : ");
    Date   due    = inputDate("Due Date");
    Date   payDt  = inputDate("Payment Date");

    Fee fee(feeId, s->getPersonId(), fType, amt, due);
    fee.payFee(payDt, "Online");
    try {
        Receipt r = fee.generateReceipt();
        r.print();
        s->addFee(fee);
    } catch (const exception& e) {
        cout << "[ERROR] " << e.what() << endl;
    }
}

void menuRaiseComplaint(HostelManagementSystem& hms) {
    printDivider("RAISE COMPLAINT");
    string roll = inputWord("Student Roll Number : ");
    Student* s = hms.findStudent(roll);
    if (!s) { cout << "[ERROR] Student not found." << endl; return; }

    string desc = inputLine("Description  : ");
    string type = inputLine("Type         : ");
    Date   date = inputDate("Date");

    s->raiseComplaint(desc, type, date);
}

void menuIssueNotice(HostelManagementSystem& hms) {
    printDivider("ISSUE NOTICE");
    string wId = inputWord("Warden ID : ");
    Warden* w = hms.findWarden(wId);
    if (!w) { cout << "[ERROR] Warden not found." << endl; return; }

    string title   = inputLine("Title         : ");
    string content = inputLine("Content       : ");
    Date   posted  = inputDate("Posted Date");
    Date   expiry  = inputDate("Expiry Date");

    Notice n = w->issueNotice(title, content, posted, expiry);
    n.display();
}

void menuGatePass(HostelManagementSystem& hms) {
    printDivider("GATE PASS REQUEST");
    string pId     = inputWord("Pass ID          : ");
    string sId     = inputWord("Student Person ID: ");
    Date   outDate = inputDate("Out Date");
    Date   inDate  = inputDate("In Date ");
    string reason  = inputLine("Reason           : ");

    GatePass gp(pId, sId, outDate, inDate, reason);
    gp.requestPass();

    string approve = inputWord("Approve gate pass? (yes/no): ");
    if (approve == "yes" || approve == "y") {
        gp.approvePass();
        gp.generatePass();
    } else {
        cout << "[INFO] Gate pass left pending." << endl;
    }
}

void menuVisitorEntry(HostelManagementSystem& hms) {
    printDivider("VISITOR ENTRY");
    string vId      = inputWord("Visitor ID   : ");
    string name     = inputLine("Name         : ");
    string relation = inputLine("Relation     : ");
    string idProof  = inputWord("ID Proof No  : ");
    string purpose  = inputLine("Purpose      : ");
    string sId      = inputWord("Student Person ID to visit: ");
    Date   date     = inputDate("Visit Date");

    Visitor v(vId, name, relation, idProof, purpose);
    v.checkIn(sId, date);
    hms.logVisitor(v);

    string co = inputWord("Check out now? (yes/no): ");
    if (co == "yes" || co == "y")
        v.checkOut();
}

void menuMaintenanceRequest(HostelManagementSystem& hms) {
    printDivider("MAINTENANCE REQUEST");
    string reqId  = inputWord("Request ID : ");
    string roomId = inputWord("Room ID    : ");
    string issue  = inputLine("Issue      : ");
    string prio   = inputWord("Priority (LOW/MEDIUM/HIGH): ");
    Date   raised = inputDate("Raised Date");

    Maintenance m(reqId, roomId, issue, prio, raised);
    m.raise();

    string staffId = inputWord("Assign Staff ID (or 'skip'): ");
    if (staffId != "skip")
        m.assignStaff(staffId);

    string resolve = inputWord("Mark as resolved now? (yes/no): ");
    if (resolve == "yes" || resolve == "y") {
        Date resDate = inputDate("Resolved Date");
        m.markResolved(resDate);
    }

    hms.addMaintenanceRequest(m);
}

void menuMessOperations() {
    printDivider("MESS OPERATIONS");
    string mId     = inputWord("Mess ID      : ");
    string hId     = inputWord("Hostel ID    : ");
    int    cap     = inputInt ("Capacity     : ");
    string timings = inputLine("Timings      : ");

    Mess mess(mId, hId, cap, timings);

    string menu = inputLine("Today's Menu : ");
    mess.updateMenu(menu);

    string fb = inputLine("Record Feedback (or 'skip'): ");
    if (fb != "skip")
        mess.recordFeedback(fb);

    mess.display();
}

void menuWardenReport(HostelManagementSystem& hms) {
    printDivider("GENERATE WARDEN REPORT");
    string wId = inputWord("Warden ID: ");
    Warden* w = hms.findWarden(wId);
    if (!w) { cout << "[ERROR] Warden not found." << endl; return; }

    Report rep = w->generateReport();
    rep.display();
}

void menuStaffOperations(HostelManagementSystem& hms) {
    printDivider("STAFF OPERATIONS");
    // We re-add the staff and operate locally for this session
    string sId = inputWord("Staff ID: ");
    cout << "  1. Mark Attendance" << endl;
    cout << "  2. Generate Payslip" << endl;
    cout << "  3. Assign Task" << endl;
    int ch = inputInt("Choice: ");

    // For simplicity, create a temp staff to demonstrate operations
    string name  = inputLine("Staff Name  : ");
    double sal   = inputDouble("Salary (Rs) : ");
    Staff tempStaff(sId, name, StaffRole::ADMIN, "General", sal,
                    Date(1,1,2020), "9AM-5PM");

    switch (ch) {
        case 1:
            tempStaff.attendDuty();
            break;
        case 2: {
            Payslip ps = tempStaff.getPayslip();
            ps.display();
            break;
        }
        case 3: {
            string task = inputLine("Task Description: ");
            tempStaff.handleTask(task);
            break;
        }
        default:
            cout << "[ERROR] Invalid choice." << endl;
    }
}
int main() {
    printDivider("HOSTEL MANAGEMENT SYSTEM");

    HostelManagementSystem hms;
    int choice = 0;

    do {
        cout << "\n============================================" << endl;
        cout << "              MAIN MENU                     " << endl;
        cout << "============================================" << endl;
        cout << "  1.  Add Hostel (with Rooms)"               << endl;
        cout << "  2.  Register Student"                      << endl;
        cout << "  3.  Register Warden"                       << endl;
        cout << "  4.  Add Staff"                             << endl;
        cout << "  5.  Apply for Room (Allotment)"            << endl;
        cout << "  6.  Pay Fee & Generate Receipt"            << endl;
        cout << "  7.  Raise Complaint"                       << endl;
        cout << "  8.  Issue Notice (Warden)"                 << endl;
        cout << "  9.  Gate Pass Request"                     << endl;
        cout << "  10. Visitor Entry"                         << endl;
        cout << "  11. Maintenance Request"                   << endl;
        cout << "  12. Mess Operations"                       << endl;
        cout << "  13. Generate Warden Report"                << endl;
        cout << "  14. Staff Operations"                      << endl;
        cout << "  15. Display All Students"                  << endl;
        cout << "  16. Display All Hostels"                   << endl;
        cout << "  17. Display All Staff"                     << endl;
        cout << "  18. Display Maintenance Requests"          << endl;
        cout << "  0.  Exit"                                  << endl;
        cout << "============================================" << endl;
        choice = inputInt("Enter choice: ");

        switch (choice) {
            case 1:  menuAddHostel(hms);              break;
            case 2:  menuRegisterStudent(hms);        break;
            case 3:  menuRegisterWarden(hms);         break;
            case 4:  menuAddStaff(hms);               break;
            case 5:  menuApplyForRoom(hms);           break;
            case 6:  menuPayFee(hms);                 break;
            case 7:  menuRaiseComplaint(hms);         break;
            case 8:  menuIssueNotice(hms);            break;
            case 9:  menuGatePass(hms);               break;
            case 10: menuVisitorEntry(hms);           break;
            case 11: menuMaintenanceRequest(hms);     break;
            case 12: menuMessOperations();            break;
            case 13: menuWardenReport(hms);           break;
            case 14: menuStaffOperations(hms);        break;
            case 15: hms.displayAllStudents();        break;
            case 16: hms.displayAllHostels();         break;
            case 17: hms.displayAllStaff();           break;
            case 18: hms.displayMaintenanceRequests();break;
            case 0:
                cout << "\nExiting Hostel Management System. Goodbye!\n" << endl;
                break;
            default:
                cout << "[ERROR] Invalid choice. Please try again." << endl;
        }
    } while (choice != 0);
    return 0;
}