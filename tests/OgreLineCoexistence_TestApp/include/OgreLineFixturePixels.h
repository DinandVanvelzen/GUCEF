/*
 *  OgreLineCoexistence_TestApp: Test application for Ogre 1.x and OgreNext in one process
 *
 *  Copyright (C) 1998 - 2026.  Dinand Vanvelzen
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *    http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 */

#ifndef GUCEF_OGRELINECOEXISTENCE_TESTAPP_OGRELINEFIXTUREPIXELS_H
#define GUCEF_OGRELINECOEXISTENCE_TESTAPP_OGRELINEFIXTUREPIXELS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#include <stdlib.h>
#include <string.h>

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The RGBA pixels of a captured frame, copied out of the engine so that the test code holds no engine types */
class COgreLineFixturePixels
{
    public:

    COgreLineFixturePixels( void ) : m_width( 0 ), m_height( 0 ), m_data() {GUCEF_TRACE;}

    void Assign( GUCEF::UInt32 width, GUCEF::UInt32 height, const void* rgba )
    {GUCEF_TRACE;

        m_width = width;
        m_height = height;
        m_data.resize( (size_t) width * height * 4 );
        if ( !m_data.empty() )
            memcpy( &m_data[ 0 ], rgba, m_data.size() );
    }

    GUCEF::UInt32 GetWidth( void ) const {GUCEF_TRACE; return m_width; }

    GUCEF::UInt32 GetHeight( void ) const {GUCEF_TRACE; return m_height; }

    /** Whether the pixel exists and has the colour, give or take 'tolerance' per channel */
    bool PixelIs( GUCEF::Int32 x, GUCEF::Int32 y, GUCEF::UInt8 r, GUCEF::UInt8 g, GUCEF::UInt8 b, GUCEF::Int32 tolerance = 3 ) const
    {GUCEF_TRACE;

        if ( x < 0 || y < 0 || x >= (GUCEF::Int32) m_width || y >= (GUCEF::Int32) m_height )
            return false;
        const GUCEF::UInt8* pixel = &m_data[ ( (size_t) y * m_width + x ) * 4 ];
        const bool same = abs( (GUCEF::Int32) pixel[ 0 ] - r ) <= tolerance && abs( (GUCEF::Int32) pixel[ 1 ] - g ) <= tolerance &&
                          abs( (GUCEF::Int32) pixel[ 2 ] - b ) <= tolerance;
        if ( !same )
        {
            GUCEF_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "COgreLineFixturePixels: pixel " << x << "," << y << " is " << (GUCEF::UInt32) pixel[ 0 ] << ","
                << (GUCEF::UInt32) pixel[ 1 ] << "," << (GUCEF::UInt32) pixel[ 2 ] << "," << (GUCEF::UInt32) pixel[ 3 ] << ", expected "
                << (GUCEF::UInt32) r << "," << (GUCEF::UInt32) g << "," << (GUCEF::UInt32) b );
        }
        return same;
    }

    private:

    GUCEF::UInt32 m_width;
    GUCEF::UInt32 m_height;
    GUCEF::vector< GUCEF::UInt8 > m_data;
};

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_OGRELINECOEXISTENCE_TESTAPP_OGRELINEFIXTUREPIXELS_H ? */
