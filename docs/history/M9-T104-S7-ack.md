# T104 S7 accepted through P3
P1 uses the existing Window FIFO, frame consumer and normalized sink.
No new storage or peer change. Git numstat against acdb5d87 for C/H files
gives five production paths +21/-3 (net +18), three tests +50/-8 (net +42).
Changed-file CCN is 385 to 388 (peak 76 unchanged). The new entry scores 1,
consume_mailboxes 26 to 28. Tests score 433 to 442 (peak 123 to 129).
Both input callbacks gain one decision, surface damage gains one and
capture main gains six from compound assertions.
Capacity, capture and native modal tests each passed three repeats.
Isolated reentrant ACK delivery passed. Early and omitted delivery
failed the pixel and event-count controls respectively.
Cached x86 build, repeat build, stale EXE rejection, 185 units, 15 integrations
and 17 checks passed. Both publications match SHA-256
c28c8c6e0f20f69d42d30285815046d4eac2bad9e72e4a3eb71c51045c54318f.

P2 combines focus and blink restoration on unfreeze. Terminal sink
failure already stops the FIFO. ACK tests now observe each fixture through
its own input context and exercise reentry and sink rejection. No ABI or
dependency changes. Git numstat against 26c6c68d gives component.c +5/-7
(net -2), capture contract +125/-74 (net +51), with both manifests updated.
CCN for consume_mailboxes fell from 28 to 25, file 358 to 355, peak 76.
Capture main fell from 129 to 113, surface damage 45 to 44. Freeze, setup
and dispatch checks score 8, 1 and 1. Test file 389 to 382, peak 129 to 113.
The S7 production set totals 385, equal to the S6 baseline.
Three ACK tests passed three repeats each. Moving dispatch earlier in an
isolated build passed. Early, missing and duplicate ACK variants failed
their expected assertions.
Cached x86 build, repeat build, stale EXE rejection, 185 units, 15 integrations
and 17 checks passed. Both publications match SHA-256
adf7ce16c66971b970f6b07223c85f3a573d8d9a7ab374ac08f078102aa92e17.

P3 1fb23bef updates the driver package. The subsequent asset change at 5482705d leaves ACK unchanged.
