/***************************************************************************
                 params.cpp -- configuration parameters management
                             -------------------
    created              : Fri Aug 13 22:27:57 CEST 1999
    copyright            : (C) 1999 by Eric Espie
    email                : torcs@free.fr
 ***************************************************************************/

/***************************************************************************
 *                                                                         *
 *   This program is free software; you can redistribute it and/or modify  *
 *   it under the terms of the GNU General Public License as published by  *
 *   the Free Software Foundation; either version 2 of the License, or     *
 *   (at your option) any later version.                                   *
 *                                                                         *
 ***************************************************************************/

/** @file
            This is the parameters manipulation API.
    @author	<a href=mailto:torcs@free.fr>Eric Espie</a>
    @ingroup	params
*/


// Research excerpt: evalUnit and GfParmUnit2SI; exact pinned params.cpp lines 2137-2283.
static void
evalUnit (char *unit, tdble *dest, int invert)
{
    // TODO: Use a static std::map<const char*, tdble> to make this code faster ?
    tdble coeff = 1.0;

    // SI units.
    if (strcmp(unit, "m") == 0) return;
    if (strcmp(unit, "N") == 0) return;
    if (strcmp(unit, "kg") == 0) return;
    if (strcmp(unit, "s") == 0) return;
    if (strcmp(unit, "rad") == 0) return;
    if (strcmp(unit, "Pa") == 0) return;
    if (strcmp(unit, "K") == 0) return;

    // Other non-SI units that are considered as SI ones (backward compatibility with TORCS).
    if ((strcmp(unit, "l") == 0) || (strcmp(unit, "litre") == 0)) return;

    // Non-SI units conversion
    // (please keep the order of the following tests : it is statistically optimized).
    if (strcmp(unit, "deg") == 0) {
    coeff = (float) (M_PI/180.0); /* rad */
    } else if ((strcmp(unit, "lbs") == 0)  || (strcmp(unit, "lb") == 0)) {
    coeff = 0.45359237f; /* kg */
    } else if ((strcmp(unit, "%") == 0) || (strcmp(unit, "percent") == 0)) {
    coeff = 0.01f;
    } else if (strcmp(unit, "mm") == 0) {
    coeff = 0.001f; /* m */
    } else if ((strcmp(unit, "rpm") == 0) || (strcmp(unit, "RPM") == 0)) {
    coeff = 0.104719755f; /* rad/s */
    } else if (strcmp(unit, "kPa") == 0) {
    coeff = 1000.0; /* Pa */
    } else if ((strcmp(unit, "feet") == 0) || (strcmp(unit, "ft") == 0)) {
    coeff = 0.304801f; /* m */
    } else if (strcmp(unit, "km") == 0) {
    coeff = 1000.0; /* m */
    } else if (strcmp(unit, "cm") == 0) {
    coeff = 0.01f; /* m */
    } else if ((strcmp(unit, "in") == 0) || (strcmp(unit, "inch") == 0) || (strcmp(unit, "inches") == 0)) {
    coeff = 0.0254f; /* m */
    } else if ((strcmp(unit, "psi") == 0) || (strcmp(unit, "PSI") == 0)){
    coeff = 6894.76f; /* Pa */
    } else if ((strcmp(unit, "mph") == 0) || (strcmp(unit, "MPH") == 0)) {
    coeff = 0.44704f; /* m/s */
    } else if ((strcmp(unit, "kph") == 0) || (strcmp(unit, "KPH") == 0)) {
        coeff = 0.277778f; /* m/s */
    } else if (strcmp(unit, "MPa") == 0) {
    coeff = 1000000.0; /* Pa */
    } else if ((strcmp(unit, "h") == 0) || (strcmp(unit, "hour") == 0) || (strcmp(unit, "hours") == 0)) {
    coeff = 3600.0; /* s */
    } else if ((strcmp(unit, "day") == 0) || (strcmp(unit, "days") == 0)) {
    coeff = 24*3600.0; /* s */
    } else if ((strcmp(unit, "slug") == 0) || (strcmp(unit, "slugs") == 0)) {
    coeff = 14.59484546f; /* kg */
    } else if (strcmp(unit, "kN") == 0) {
    coeff = 1000.0f; /* N */
    } else if (strcmp(unit, "cc") == 0) {
    coeff = 0.001f; /* l */
    } else if (strcmp(unit, "ci") == 0) {
    coeff = 0.0163871f; /* l */
    } else if (strcmp(unit, "C") == 0) {
        if (invert)
            *dest -= ZEROC; /* Kelvin to Celsius */
        else
            *dest += ZEROC; /* Celsius to Kelvin */
    return;
    }

    if (invert) {
    *dest /= coeff;
    } else {
    *dest *= coeff;
    }

    return;
}

/** Convert a value in "units" into SI.
    @ingroup	paramsdata
    @param	unit	unit name
    @param	val	value in units
    @return	the value in corresponding SI unit
    @warning	The supported units are:
    <br><ul><li><b>feet</b> or <b>ft</b>  converted to <b>m</b></li>
            <li><b>inches</b> or <b>in</b> converted to <b>m</b></li>
            <li><b>lbs</b> converted to <b>kg</b></li>
            <li><b>slug</b> or <b>slugs</b> converted to <b>kg</b></li>
            <li><b>h</b> or <b>hours</b> converted to <b>s</b></li>
            <li><b>day</b> or <b>days</b> converted to <b>s</b></li>
            <li><b>km</b> converted to <b>m</b></li>
            <li><b>cm</b> converted to <b>m</b></li>
            <li><b>mm</b> converted to <b>m</b></li>
            <li><b>kPa</b> converted to <b>Pa</b></li>
            <li><b>deg</b> converted to <b>rad</b></li>
            <li><b>rpm</b> or <b>RPM</b> converted to <b>rad/s</b></li>
            <li><b>percent</b> or <b>%</b> divided by <b>100</b></li>
            <li><b>C</b> converted to <b>K</b></li>
         </ul>
         <br>All other units are considered SI, and thus not converted (coef=1)
    @see	GfParmSI2Unit
 */
tdble
GfParmUnit2SI (const char *unit, tdble val)
{
    char buf[256];
    int  idx;
    const char *s;
    int  inv;
    tdble dest = val;

    if ((unit == NULL) || (strlen(unit) == 0)) return dest;

    s = unit;
    buf[0] = 0;
    inv = 0;
    idx = 0;

    while (*s != 0) {
        switch (*s) {
            case '.':
                evalUnit(buf, &dest, inv);
                buf[0] = 0;
                idx = 0;
                break;
            case '/':
                evalUnit(buf, &dest, inv);
                buf[0] = 0;
                idx = 0;
                inv = 1;
                break;
            case '2':
                evalUnit(buf, &dest, inv);
                evalUnit(buf, &dest, inv);
                buf[0] = 0;
                idx = 0;
                break;
            default:
                buf[idx++] = *s;
                buf[idx] = 0;
                break;
        }
        s++;
    }

    evalUnit(buf, &dest, inv);
    return dest;
}
