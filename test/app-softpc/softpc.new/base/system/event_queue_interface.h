#ifndef SOFTPC_TEST_EVENT_QUEUE_INTERFACE_H
#define SOFTPC_TEST_EVENT_QUEUE_INTERFACE_H

/* Run each probe after reset with host clock delivery stopped. */
void softpc_test_verify_event_queue(void);
void softpc_test_verify_event_queue_archive(void);

#endif
