/**
 * @file config.h
 * @author 
 * Noah Mellish-Temple (nme51), Haleemah Sadiyah Mann (hsm95)
 * @date 17 October 2025
 * @brief Defines global configuration constants for game settings and signals.
 */

#ifndef CONFIG_H
#define CONFIG_H

#include <stdint.h>

/* ------------------------ System Configuration ------------------------ */

/**
 * @brief The pacer update rate in Hz
 */
#define PACER_RATE 500

/**
 * @brief The message display rate for TinyGL text scrolling
 */
#define MESSAGE_RATE 10

/* ------------------------ Game Configuration ------------------------ */

/** Maximum number of coordinates in a single ship */
#define SHIP_MAX_LENGTH 4

/** Total number of ships per player */
#define FLEET_SIZE 3

/* ------------------------ Game Signals ------------------------ */

/**
 * @brief IR signal indicating a bomb missed all ship
 */
#define SHIP_MISSED 0

/**
 * @brief IR signal indicating a bomb hit a ship
 */
#define SHIP_HIT 1

/**
 * @brief IR signal indicating a bomb hit a ship and sunk it
 */
#define SUNK_SHIP_SIGNAL 2

#endif /* CONFIG_H  */