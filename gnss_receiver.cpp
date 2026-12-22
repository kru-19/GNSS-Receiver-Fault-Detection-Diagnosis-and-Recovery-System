
#include <iostream>
#include <limits>
using namespace std;

// Receiver States
enum ReceiverState
{
    POWER_OFF,
    BOOTING,
    GNSS_INITIALIZATION,
    ACQUIZATION,
    TRACKING,
    GNSS_NAVIGATION_READY
};

// Receiver Faults
enum ReceiverFault
{
    NO_FAULT,
    GNSS_INIT_FAILURE,
    ACQUIZATION_TIMEOUT,
    FIX_LOST,
    INVALID_GNSS_DATA
};

// Recovery Actions
enum RecoveryAction
{
    NO_RECOVERY,
    REINITIALIZE_GNSS_INIT,
    RETRY_ACQUIZATION,
    RESTART_ACQUIZATION,
    RETRY_DATA_RECEPTION
};

// Recovery Status
enum class RecoveryStatus
{
    NOT_VERIFIED,
    SUCCESS,
    FAILED
};

class GNSSReceiver
{
private:
    ReceiverState state;
    ReceiverFault fault;
    RecoveryAction action;
    RecoveryStatus status;

    bool recovery_executed;

public:
    int no_of_satellites;
    bool gnss_fix_avail;
    bool nav_data_valid;

    // Constructor
    GNSSReceiver()
    {
        state = POWER_OFF;
        fault = NO_FAULT;
        action = NO_RECOVERY;
        status = RecoveryStatus::NOT_VERIFIED;

        recovery_executed = false;

        no_of_satellites = 0;
        gnss_fix_avail = false;
        nav_data_valid = false;
    }

    // POWER ON
    void power_on()
    {
        if (state == POWER_OFF && fault == NO_FAULT)
        {
            state = BOOTING;
            cout << "Receiver powered ON." << endl;
        }
        else
        {
            cout << "Receiver cannot be powered ON." << endl;
        }

        dsp_current_state();
    }

    // BOOTING
    void booting()
    {
        if (state == BOOTING && fault == NO_FAULT)
        {
            state = GNSS_INITIALIZATION;
            cout << "Booting successful." << endl;
        }
        else
        {
            cout << "Booting cannot be performed." << endl;
        }

        dsp_current_state();
    }

    // GNSS INITIALIZATION
    void gnss_init()
    {
        bool recovery_allowed =
            (fault == GNSS_INIT_FAILURE &&
             action == REINITIALIZE_GNSS_INIT &&
             recovery_executed);

        if (state == GNSS_INITIALIZATION &&
            (fault == NO_FAULT || recovery_allowed))
        {
            state = ACQUIZATION;
            cout << "GNSS Initialization Successful." << endl;
            cout << "Satellites started acquiring..." << endl;
        }
        else
        {
            cout << "GNSS Initialization Unsuccessful." << endl;
        }

        dsp_current_state();
    }

    // SATELLITE ACQUISITION
    void acq()
    {
        if (state == ACQUIZATION && fault == NO_FAULT)
        {
            state = TRACKING;
            cout << "Satellites acquired successfully." << endl;
            cout << "Receiver started tracking satellites..." << endl;
        }
        else
        {
            cout << "Satellite acquisition cannot be performed." << endl;
        }

        dsp_current_state();
    }

    // NAVIGATION READY
    void navi_ready()
    {
        if (state == TRACKING &&
            fault == NO_FAULT &&
            no_of_satellites >= 4 &&
            gnss_fix_avail &&
            nav_data_valid)
        {
            state = GNSS_NAVIGATION_READY;

            cout << "Navigation fix obtained successfully." << endl;
            cout << "Receiver is ready for navigation." << endl;
        }
        else
        {
            cout << "Navigation cannot be started." << endl;
            cout << "Check receiver state and GNSS conditions." << endl;
        }

        dsp_current_state();
    }

    // CHECK WHETHER A FAULT ALREADY EXISTS
    bool fault_check()
    {
        if (fault != NO_FAULT)
        {
            cout << "An existing fault must be recovered first." << endl;
            dsp_curr_fault();
            return false;
        }

        return true;
    }

    // GNSS INITIALIZATION FAILURE
    void gnss_init_failure()
    {
        if (!fault_check())
            return;

        if (state == GNSS_INITIALIZATION)
        {
            fault = GNSS_INIT_FAILURE;
            status = RecoveryStatus::NOT_VERIFIED;

            cout << "GNSS initialization failure detected." << endl;
        }
        else
        {
            cout << "GNSS initialization fault cannot be detected." << endl;
            return;
        }

        dsp_curr_fault();
        dsp_current_state();
    }

    // ACQUISITION TIMEOUT
    void acq_timeout()
    {
        if (!fault_check())
            return;

        if (state == ACQUIZATION)
        {
            fault = ACQUIZATION_TIMEOUT;
            status = RecoveryStatus::NOT_VERIFIED;

            cout << "Satellite acquisition timeout detected." << endl;
        }
        else
        {
            cout << "Acquisition fault cannot be detected." << endl;
            return;
        }

        dsp_curr_fault();
        dsp_current_state();
    }

    // FIX LOST
    void fix_lost()
    {
        if (!fault_check())
            return;

        if (state == TRACKING || state == GNSS_NAVIGATION_READY)
        {
            fault = FIX_LOST;
            status = RecoveryStatus::NOT_VERIFIED;

            cout << "GNSS fix lost detected." << endl;
        }
        else
        {
            cout << "FIX_LOST fault cannot be detected in current state." << endl;
            return;
        }

        dsp_curr_fault();
        dsp_current_state();
    }

    // INVALID GNSS DATA
    void invalid_gnss_data()
    {
        if (!fault_check())
            return;

        if (state == TRACKING || state == GNSS_NAVIGATION_READY)
        {
            fault = INVALID_GNSS_DATA;
            status = RecoveryStatus::NOT_VERIFIED;

            cout << "Invalid GNSS data detected." << endl;
        }
        else
        {
            cout << "Invalid GNSS data fault cannot be detected in current state." << endl;
            return;
        }

        dsp_curr_fault();
        dsp_current_state();
    }

    // FAULT DIAGNOSIS
    void diagnoise_fault()
    {
        cout << "\n========== FAULT DIAGNOSIS ==========" << endl;

        switch (fault)
        {
        case NO_FAULT:
            cout << "No fault detected." << endl;
            break;

        case GNSS_INIT_FAILURE:
            cout << "Fault : GNSS_INIT_FAILURE" << endl;
            cout << "Diagnosis : GNSS subsystem initialization failed." << endl;
            cout << "Recommended Action : Reinitialize GNSS subsystem." << endl;
            break;

        case ACQUIZATION_TIMEOUT:
            cout << "Fault : ACQUIZATION_TIMEOUT" << endl;
            cout << "Diagnosis : Satellites were not acquired within the expected time." << endl;
            cout << "Recommended Action : Retry satellite acquisition." << endl;
            break;

        case FIX_LOST:
            cout << "Fault : FIX_LOST" << endl;
            cout << "Diagnosis : Receiver lost navigation fix." << endl;
            cout << "Recommended Action : Restart satellite acquisition." << endl;
            break;

        case INVALID_GNSS_DATA:
            cout << "Fault : INVALID_GNSS_DATA" << endl;
            cout << "Diagnosis : Received GNSS data failed validation." << endl;
            cout << "Recommended Action : Retry data reception." << endl;
            break;
        }

        cout << "======================================" << endl;
        dsp_current_state();
    }

    // SELECT RECOVERY ACTION
    void select_recovery_action()
    {
        if (fault == NO_FAULT)
        {
            cout << "No fault detected. Recovery action cannot be selected." << endl;
            return;
        }

        switch (fault)
        {
        case GNSS_INIT_FAILURE:
            action = REINITIALIZE_GNSS_INIT;
            break;

        case ACQUIZATION_TIMEOUT:
            action = RETRY_ACQUIZATION;
            break;

        case FIX_LOST:
            action = RESTART_ACQUIZATION;
            break;

        case INVALID_GNSS_DATA:
            action = RETRY_DATA_RECEPTION;
            break;

        case NO_FAULT:
            action = NO_RECOVERY;
            break;
        }

        recovery_executed = false;
        status = RecoveryStatus::NOT_VERIFIED;

        cout << "\n========== RECOVERY STRATEGY ==========" << endl;

        dsp_curr_fault();
        dsp_recovery_action();

        cout << "========================================" << endl;
    }

    // EXECUTE RECOVERY ACTION
    void execute_recovery_action()
    {
        if (fault == NO_FAULT)
        {
            cout << "No fault is present." << endl;
            cout << "Recovery is not required." << endl;
            return;
        }

        if (action == NO_RECOVERY)
        {
            cout << "Please select a recovery action first." << endl;
            return;
        }

        if (recovery_executed)
        {
            cout << "Recovery has already been executed." << endl;
            cout << "Verify the recovery before executing again." << endl;
            return;
        }

        cout << "\n========== RECOVERY EXECUTION ==========" << endl;

        dsp_curr_fault();
        dsp_recovery_action();

        switch (action)
        {
        case REINITIALIZE_GNSS_INIT:

            if (fault != GNSS_INIT_FAILURE)
                break;

            cout << "Reinitializing GNSS subsystem..." << endl;

            state = GNSS_INITIALIZATION;
            recovery_executed = true;

            cout << "GNSS subsystem reinitialized." << endl;
            break;

        case RETRY_ACQUIZATION:

            if (fault != ACQUIZATION_TIMEOUT)
                break;

            cout << "Retrying satellite acquisition..." << endl;

            state = ACQUIZATION;
            recovery_executed = true;

            cout << "Satellite acquisition restarted." << endl;
            break;

        case RESTART_ACQUIZATION:

            if (fault != FIX_LOST)
                break;

            cout << "Restarting satellite acquisition..." << endl;

            state = ACQUIZATION;
            recovery_executed = true;

            cout << "Receiver moved back to acquisition." << endl;
            break;

        case RETRY_DATA_RECEPTION:

            if (fault != INVALID_GNSS_DATA)
                break;

            cout << "Retrying GNSS data reception..." << endl;

            recovery_executed = true;
            break;

        case NO_RECOVERY:
            cout << "No recovery action available." << endl;
            break;
        }

        if (!recovery_executed)
        {
            cout << "Recovery action is not valid for the current fault." << endl;
        }

        cout << "========================================" << endl;

        dsp_current_state();
        dsp_curr_fault();
    }

    // UPDATE GNSS CONDITIONS
    void update_gnss_conditions()
    {
        int choice;

        cout << "\nEnter the number of satellites detected: ";
        cin >> no_of_satellites;

        while (cin.fail() || no_of_satellites < 0)
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Invalid satellite count. Enter again: ";
            cin >> no_of_satellites;
        }

        cout << "\n========== GNSS FIX STATUS ==========" << endl;
        cout << "1. Fix Available" << endl;
        cout << "2. Fix Not Available" << endl;
        cout << "Enter choice: ";

        cin >> choice;

        while (cin.fail() || (choice != 1 && choice != 2))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Invalid choice. Enter 1 or 2: ";
            cin >> choice;
        }

        gnss_fix_avail = (choice == 1);

        cout << "\n========== NAVIGATION DATA ==========" << endl;
        cout << "1. Valid Data" << endl;
        cout << "2. Invalid Data" << endl;
        cout << "Enter choice: ";

        cin >> choice;

        while (cin.fail() || (choice != 1 && choice != 2))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Invalid choice. Enter 1 or 2: ";
            cin >> choice;
        }

        nav_data_valid = (choice == 1);

        dsp_gnss_conditions();
    }

    // DISPLAY GNSS CONDITIONS
    void dsp_gnss_conditions() const
    {
        cout << "\n========== GNSS CONDITIONS ==========" << endl;

        cout << "Satellite Count : " << no_of_satellites << endl;

        cout << "GNSS Fix : ";
        cout << (gnss_fix_avail ? "AVAILABLE" : "NOT AVAILABLE") << endl;

        cout << "Navigation Data : ";
        cout << (nav_data_valid ? "VALID" : "INVALID") << endl;

        cout << "=====================================" << endl;
    }

    // VERIFY RECOVERY
    void recovery_status_verify()
    {
        cout << "\n========== RECOVERY VERIFICATION ==========" << endl;

        if (fault == NO_FAULT)
        {
            cout << "No active fault. Nothing to verify." << endl;
            cout << "===========================================" << endl;
            return;
        }

        if (!recovery_executed)
        {
            cout << "Execute recovery before verification." << endl;
            cout << "===========================================" << endl;
            return;
        }

        bool recovery_success = false;

        switch (fault)
        {
        case GNSS_INIT_FAILURE:

            if (state == GNSS_INITIALIZATION)
            {
                // Initialization must complete before verification.
                cout << "Select option 3 to complete GNSS initialization first." << endl;
            }
            else if (state == ACQUIZATION)
            {
                recovery_success = true;
                cout << "GNSS initialization completed successfully." << endl;
            }
            break;

        case ACQUIZATION_TIMEOUT:

            if (no_of_satellites >= 4 && gnss_fix_avail)
            {
                recovery_success = true;
                state = TRACKING;
                cout << "Satellite acquisition successful." << endl;
            }
            else
            {
                cout << "Insufficient satellites or GNSS fix unavailable." << endl;
            }
            break;

        case FIX_LOST:

            if (no_of_satellites >= 4 && gnss_fix_avail)
            {
                recovery_success = true;
                state = TRACKING;
                cout << "GNSS fix restored." << endl;
            }
            else
            {
                cout << "GNSS fix could not be restored." << endl;
            }
            break;

        case INVALID_GNSS_DATA:

            if (nav_data_valid)
            {
                recovery_success = true;
                cout << "Valid GNSS data received." << endl;
            }
            else
            {
                cout << "GNSS data is still invalid." << endl;
            }
            break;

        case NO_FAULT:
            break;
        }

        if (recovery_success)
        {
            status = RecoveryStatus::SUCCESS;

            fault = NO_FAULT;
            action = NO_RECOVERY;
            recovery_executed = false;

            cout << "Recovery Verification : SUCCESS" << endl;
            cout << "Fault cleared successfully." << endl;
        }
        else
        {
            status = RecoveryStatus::FAILED;

            cout << "Recovery Verification : FAILED" << endl;
            cout << "Fault remains active." << endl;
        }

        cout << "===========================================" << endl;

        dsp_current_state();
        dsp_curr_fault();
        dsp_recovery_action();
        dsp_recovery_status();
    }

    // RESTART RECEIVER
    void restart_receiver()
    {
        cout << "\n========== RECEIVER RESTART ==========" << endl;

        state = POWER_OFF;
        fault = NO_FAULT;
        action = NO_RECOVERY;
        status = RecoveryStatus::NOT_VERIFIED;

        recovery_executed = false;

        // Reset GNSS conditions
        no_of_satellites = 0;
        gnss_fix_avail = false;
        nav_data_valid = false;

        cout << "GNSS Receiver has been restarted." << endl;
        cout << "All fault and recovery information reset." << endl;

        cout << "======================================" << endl;

        dsp_current_state();
    }

    // DISPLAY CURRENT STATE
    void dsp_current_state() const
    {
        switch (state)
        {
        case POWER_OFF:
            cout << "Current State: POWER_OFF" << endl;
            break;

        case BOOTING:
            cout << "Current State: BOOTING" << endl;
            break;

        case GNSS_INITIALIZATION:
            cout << "Current State: GNSS_INITIALIZATION" << endl;
            break;

        case ACQUIZATION:
            cout << "Current State: ACQUIZATION" << endl;
            break;

        case TRACKING:
            cout << "Current State: TRACKING" << endl;
            break;

        case GNSS_NAVIGATION_READY:
            cout << "Current State: GNSS_NAVIGATION_READY" << endl;
            break;
        }
    }

    // DISPLAY CURRENT FAULT
    void dsp_curr_fault() const
    {
        switch (fault)
        {
        case NO_FAULT:
            cout << "Fault : NO_FAULT" << endl;
            break;

        case GNSS_INIT_FAILURE:
            cout << "Fault : GNSS_INIT_FAILURE" << endl;
            break;

        case ACQUIZATION_TIMEOUT:
            cout << "Fault : ACQUIZATION_TIMEOUT" << endl;
            break;

        case FIX_LOST:
            cout << "Fault : FIX_LOST" << endl;
            break;

        case INVALID_GNSS_DATA:
            cout << "Fault : INVALID_GNSS_DATA" << endl;
            break;
        }
    }

    // DISPLAY RECOVERY ACTION
    void dsp_recovery_action() const
    {
        switch (action)
        {
        case NO_RECOVERY:
            cout << "Recovery Action : NO_ACTION" << endl;
            break;

        case REINITIALIZE_GNSS_INIT:
            cout << "Recovery Action : REINITIALIZE_GNSS" << endl;
            break;

        case RETRY_ACQUIZATION:
            cout << "Recovery Action : RETRY_ACQUISITION" << endl;
            break;

        case RESTART_ACQUIZATION:
            cout << "Recovery Action : RESTART_ACQUISITION" << endl;
            break;

        case RETRY_DATA_RECEPTION:
            cout << "Recovery Action : RETRY_DATA_RECEPTION" << endl;
            break;
        }
    }

    // DISPLAY RECOVERY STATUS
    void dsp_recovery_status() const
    {
        cout << "Recovery Status : ";

        switch (status)
        {
        case RecoveryStatus::NOT_VERIFIED:
            cout << "NOT_VERIFIED";
            break;

        case RecoveryStatus::SUCCESS:
            cout << "SUCCESS";
            break;

        case RecoveryStatus::FAILED:
            cout << "FAILED";
            break;
        }

        cout << endl;
    }
};

// MAIN FUNCTION
int main()
{
    GNSSReceiver receiver;

    int choice = 0;

    do
    {
        cout << "\n----------------------------------------------" << endl;
        cout << "------------ GNSS RECEIVER SYSTEM ------------" << endl;
        cout << "----------------------------------------------" << endl;

        cout << "\n1. POWER ON" << endl;
        cout << "2. BOOTING" << endl;
        cout << "3. GNSS INITIALIZATION" << endl;
        cout << "4. ACQUIZATION" << endl;
        cout << "5. GNSS NAVIGATION READY" << endl;

        cout << "\n--- FAULT DETECTION ---" << endl;
        cout << "6. DETECT GNSS INITIALIZATION FAILURE" << endl;
        cout << "7. DETECT ACQUISITION TIMEOUT" << endl;
        cout << "8. DETECT FIX LOST" << endl;
        cout << "9. DETECT INVALID GNSS DATA" << endl;

        cout << "\n--- DIAGNOSIS AND RECOVERY ---" << endl;
        cout << "10. DIAGNOSE FAULT" << endl;
        cout << "11. SELECT RECOVERY ACTION" << endl;
        cout << "12. EXECUTE RECOVERY" << endl;

        cout << "\n--- GNSS CONDITIONS ---" << endl;
        cout << "13. UPDATE GNSS CONDITIONS" << endl;
        cout << "14. DISPLAY GNSS CONDITIONS" << endl;
        cout << "15. VERIFY RECOVERY" << endl;

        cout << "\n--- STATUS ---" << endl;
        cout << "16. DISPLAY CURRENT STATE" << endl;
        cout << "17. DISPLAY CURRENT FAULT" << endl;
        cout << "18. RESTART GNSS RECEIVER" << endl;
        cout << "19. EXIT" << endl;

        cout << "\nENTER YOUR CHOICE: ";

        if (!(cin >> choice))
        {
            if (cin.eof())
                break;

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Invalid input. Enter a number." << endl;
            continue;
        }

        switch (choice)
        {
        case 1:
            receiver.power_on();
            break;

        case 2:
            receiver.booting();
            break;

        case 3:
            receiver.gnss_init();
            break;

        case 4:
            receiver.acq();
            break;

        case 5:
            receiver.navi_ready();
            break;

        case 6:
            receiver.gnss_init_failure();
            break;

        case 7:
            receiver.acq_timeout();
            break;

        case 8:
            receiver.fix_lost();
            break;

        case 9:
            receiver.invalid_gnss_data();
            break;

        case 10:
            receiver.diagnoise_fault();
            break;

        case 11:
            receiver.select_recovery_action();
            break;

        case 12:
            receiver.execute_recovery_action();
            break;

        case 13:
            receiver.update_gnss_conditions();
            break;

        case 14:
            receiver.dsp_gnss_conditions();
            break;

        case 15:
            receiver.recovery_status_verify();
            break;

        case 16:
            receiver.dsp_current_state();
            break;

        case 17:
            receiver.dsp_curr_fault();
            break;

        case 18:
            receiver.restart_receiver();
            break;

        case 19:
            cout << "Exiting GNSS Receiver System." << endl;
            break;

        default:
            cout << "Invalid choice. Select between 1 and 19." << endl;
            break;
        }

    } while (choice != 19);

    return 0;
}
