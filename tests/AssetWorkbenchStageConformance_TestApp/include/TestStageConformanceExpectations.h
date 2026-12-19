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


#ifndef ASSETWORKBENCHSTAGECONFORMANCE_TESTAPP_EXPECTATIONS_H
#define ASSETWORKBENCHSTAGECONFORMANCE_TESTAPP_EXPECTATIONS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What the conformance suite expects of one cook target where the lines differ. The values of a target that has no entry are
 *  those of the strictest line, so that a new target has to be written down here before it passes with a looser tolerance
 */
class CStageConformanceExpectations
{
    public:

    /** The expectations of a cook target ("ogre", "ogrenext") */
    explicit CStageConformanceExpectations( const GUCEF::CORE::CString& cookTarget );

    /** The tolerance per channel of an unlit colour that is read back from a stage (8 bit channels) */
    GUCEF::Int32 GetColourTolerance( void ) const;

    /** The tolerance per channel of a colour at the edge of a line (anti-aliasing) */
    GUCEF::Int32 GetLineTolerance( void ) const;

    /** Whether the target is one that the suite has a table entry for */
    bool IsKnownTarget( void ) const;

    /** Whether the stage of the target makes line sets; the cases of the line sets are skipped for a target that has none */
    bool HasLineSets( void ) const;

    /** Whether the stage of the target has a bloom compositor behind CIWorkbenchStage::SetBloomEnabled(); a target without one keeps it off */
    bool HasBloom( void ) const;

    private:

    GUCEF::CORE::CString m_target;
    GUCEF::Int32 m_colourTolerance;
    GUCEF::Int32 m_lineTolerance;
    bool m_known;
    bool m_hasLineSets;
    bool m_hasBloom;
};

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHSTAGECONFORMANCE_TESTAPP_EXPECTATIONS_H ? */
