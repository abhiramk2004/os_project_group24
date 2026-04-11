#  xv6 Fork System Call Modification

##Overview

This project involves modifying the ** system call** in the xv6 (RISC-V) operating system to enhance process creation behavior by introducing additional features like **priority inheritance** and **fork tracking**.

---

##  Objectives

* Modify the default  implementation
* Introduce **priority-based attributes**
* Track the number of forks created by a process
* Add debugging output for better visibility

---

## Modifications Implemented

###  1. Priority Inheritance

* Each child process inherits the priority of its parent.
* Helps in extending the system towards **priority-based scheduling**.



---

### 2. Fork Counter

* A new variable  is added to track how many times a process has called .



---

###  3. Debug Output

* Added kernel-level debug print to observe fork behavior in real-time.



---

## 🗂️ Files Modified

| File            | Changes                                    |
| --------------- | ------------------------------------------ |
|  | Modified  implementation          |
|  | Added new variables in        |
|  | Initialized new variables in  |

---

##  New Variables Added

In :



---

##  Initialization

Inside :



---

##  Testing

A user-level test program () was created to verify:

* Correct parent-child creation
* Proper execution of fork
* Debug output from kernel

### Sample Output:



---

## Key Concepts Demonstrated

* Process creation in operating systems
* Kernel vs User space separation
* Data structure modification in OS
* Debugging in kernel space
* Concept of **priority inheritance**


## Conclusion

This modification successfully extends the functionality of the  system call by introducing additional process attributes and tracking mechanisms, providing a foundation for more advanced scheduling and monitoring features.

---
