# xv6 Enhancements: Shared Memory IPC and Fork System Call Modification

## Overview
This project enhances the xv6-riscv operating system by implementing shared memory-based inter-process communication (IPC) and modifying the fork system call to improve process management. The goal is to enable efficient communication between processes while extending process creation with additional attributes such as priority inheritance and fork tracking.

---

## Shared Memory IPC Implementation

### Description
Shared memory support is introduced using new system calls `shmget` and `shmat`, allowing independent processes to access the same physical memory region. Unlike the default xv6 behavior, where memory is duplicated during process creation, this implementation maps shared pages to a common physical address.

### Key Improvements
- Eliminates unnecessary memory duplication  
- Enables real-time data sharing between processes  
- Ensures shared memory persists even after process termination  

---

## Fork System Call Modification

### Description
The fork system call is extended to include additional process-level attributes. This enhances process creation by introducing better tracking and control mechanisms.

### Key Improvements
- **Priority Inheritance:** Child process inherits the parent's priority  
- **Fork Tracking:** Each process maintains a count of how many times it invokes fork  
- Improves process monitoring and debugging  

---

## Technical Comparison (Before vs After)

### 1. Process Forking (uvmcopy)
- **Before:** Memory was duplicated using `kalloc()`, creating isolated copies  
- **After:** Shared pages are mapped to the same physical memory  
- **Impact:** Enables true shared memory communication  

---

### 2. Process Exit (uvmunmap)
- **Before:** All memory pages were freed using `kfree()`  
- **After:** Shared pages are protected and not freed  
- **Impact:** Data remains accessible across processes  

---

### 3. Memory Mapping Access
- **Before:** `mappages` was static and restricted to `vm.c`  
- **After:** Made globally accessible for system calls  
- **Impact:** Enables flexible shared memory mapping  

---

### 4. Process Creation (Fork)
- **Before:** Fork only duplicated process state  
- **After:** Fork includes priority inheritance and fork tracking  
- **Impact:** Enhances process control and extensibility  

---

### 5. Priority Handling
- **Before:** No priority field existed  
- **After:** Added `priority` field and inheritance mechanism  
- **Impact:** Supports future priority-based scheduling  

---

### 6. Fork Tracking
- **Before:** No tracking mechanism  
- **After:** Added `fork_count` variable  
- **Impact:** Improves monitoring and debugging  

---

## Verification Results

### Shared Memory Test (user/shm_test.c)
- Parent creates shared memory  
- Child writes "IIT" and exits  
- Parent reads the same data  

**Output:**
$ shm_test
Child wrote: IIT
Parent reads: IIT

---

### Fork Modification Testing
- Verified correct parent-child process creation  
- Confirmed priority inheritance  
- Verified fork count increment  
- Observed expected behavior through kernel outputs  

---

## Key Concepts Demonstrated
- Inter-Process Communication (IPC)  
- Shared memory management  
- Process creation and lifecycle  
- Kernel vs user space separation  
- Memory mapping techniques  
- Debugging in kernel space  
- Priority inheritance  

---
