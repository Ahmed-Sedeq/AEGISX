#ifndef AEGIS_PROJECT_CONFIG_H
#define AEGIS_PROJECT_CONFIG_H

/* CPU clock expected by the firmware and delay library. This does not
 * configure the physical clock source or fuse bits. */
#define F_CPU 16000000UL

/* Select the target node for this build: 1 = ETA32, 2 = standalone MCU. */
#ifndef NODE_ID
#define NODE_ID 2
#endif

#if (NODE_ID != 1) && (NODE_ID != 2)
#error "NODE_ID must be either 1 or 2"
#endif

#endif /* AEGIS_PROJECT_CONFIG_H */
