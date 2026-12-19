/*
 *  AssetWorkbenchStageConformance_TestApp: Test application for what every stage backend of the asset workbench has to do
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


/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "TestStageConformanceExpectations.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CStageConformanceExpectations::CStageConformanceExpectations( const CORE::CString& cookTarget )
    : m_target( cookTarget )
    , m_colourTolerance( 3 )
    , m_lineTolerance( 90 )
    , m_known( false )
    , m_hasLineSets( false )
    , m_hasBloom( false )
{GUCEF_TRACE;

    // Ogre 1.x writes the clear colour as it is given
    if ( "ogre" == cookTarget )
    {
        m_colourTolerance = 3;
        m_lineTolerance = 90;
        m_known = true;
        m_hasLineSets = true;
        m_hasBloom = true;
    }

    // OgreNext writes the clear colour into a target of 8 bits per channel without gamma, as it is given
    if ( "ogrenext" == cookTarget )
    {
        m_colourTolerance = 3;
        m_lineTolerance = 90;
        m_known = true;
        m_hasLineSets = true;
        m_hasBloom = true;
    }
}

/*-------------------------------------------------------------------------*/

Int32
CStageConformanceExpectations::GetColourTolerance( void ) const
{GUCEF_TRACE;

    return m_colourTolerance;
}

/*-------------------------------------------------------------------------*/

Int32
CStageConformanceExpectations::GetLineTolerance( void ) const
{GUCEF_TRACE;

    return m_lineTolerance;
}

/*-------------------------------------------------------------------------*/

bool
CStageConformanceExpectations::IsKnownTarget( void ) const
{GUCEF_TRACE;

    return m_known;
}

/*-------------------------------------------------------------------------*/

bool
CStageConformanceExpectations::HasLineSets( void ) const
{GUCEF_TRACE;

    return m_hasLineSets;
}

/*-------------------------------------------------------------------------*/

bool
CStageConformanceExpectations::HasBloom( void ) const
{GUCEF_TRACE;

    return m_hasBloom;
}

/*-------------------------------------------------------------------------*/
