# xv6 Shared Memory IPC Implementation

## Project Overview
This project modifies the xv6-riscv kernel to support Inter-Process Communication (IPC) via shared memory. By introducing shmget and shmat system calls, we allow independent processes to communicate through a shared physical RAM page. Additionally, the fork system call has been enhanced to improve process management through priority inheritance and fork tracking.

---

## Technical Comparison (Before vs. After)

### 1. Process Forking (kernel/vm.c -> uvmcopy)
* **Before:** Standard xv6 duplicated every page using kalloc(). The child received a private copy of the parent's data; changes made by the child were invisible to the parent.
* **After:** The kernel now checks if a physical address exists in the global shm_table. If a match is found, it skips new allocation and maps the child's virtual address to the exact same physical page.
* **Result:** Enables true memory sharing between Parent and Child processes.

---

### 2. Process Exit (kernel/vm.c -> uvmunmap)
* **Before:** When a process exited, the kernel called kfree() on all its valid pages, immediately wiping the data and returning the RAM to the free list.
* **After:** Shared pages are identified within uvmunmap and protected from kfree().
* **Result:** Data written by the Child persists in physical RAM, allowing the Parent to read it even after the Child has terminated.

---

### 3. Memory Mapping Access
* **Before:** The mappages function was defined with the static keyword, making it private to vm.c.
* **After:** The static keyword was removed, making mappages an extern function. This allows system calls in sysproc.c to manually link virtual addresses to shared physical RAM.
* **Result:** Enables flexible shared memory mapping.

---

### 4. Process Creation (Fork System Call)
* **Before:** The fork system call only duplicated process state without additional attributes.
* **After:** Fork is modified to include priority inheritance and fork tracking.
* **Result:** Enhances process creation with additional control and monitoring capabilities.

---

### 5. Priority Handling
* **Before:** No priority field existed in the process structure.
* **After:** A `priority` variable is added and inherited by the child process during fork.
* **Result:** Provides a foundation for priority-based scheduling.

---

### 6. Fork Tracking
* **Before:** No mechanism existed to track how many times fork was called.
* **After:** A `fork_count` variable is added and incremented on each fork call.
* **Result:** Enables monitoring and debugging of process creation behavior.

---

## Verification Results

### Shared Memory Test (user/shm_test.c)
1. Parent creates shared memory  
2. Child writes "IIT" and exits  
3. Parent reads "IIT" from the same memory  

**Successful Shell Output:**

---

### Fork Modification Testing
- Verified correct parent-child process creation  
- Confirmed priority inheritance  
- Verified fork count increment  
- Observed debug behavior through kernel outputs  

---

## Key Concepts Demonstrated
- Inter-Process Communication (IPC)  
- Shared memory management  
- Process creation and lifecycle  
- Kernel vs User space separation  
- Memory mapping techniques  
- Debugging in kernel space  
- Priority inheritance  

---
