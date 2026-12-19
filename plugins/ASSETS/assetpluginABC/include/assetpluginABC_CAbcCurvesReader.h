/*
 *  assetpluginABC: CAbcCurvesReader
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

#ifndef GUCEF_ASSETPLUGIN_ABC_CABCCURVESREADER_H
#define GUCEF_ASSETPLUGIN_ABC_CABCCURVESREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_ABC_CABCCOMPOUND_H
#include "assetpluginABC_CAbcCompound.h"
#define GUCEF_ASSETPLUGIN_ABC_CABCCOMPOUND_H
#endif /* GUCEF_ASSETPLUGIN_ABC_CABCCOMPOUND_H ? */

#ifndef GUCEF_ASSETPLUGIN_ABC_MACROS_H
#include "assetpluginABC_macros.h"
#define GUCEF_ASSETPLUGIN_ABC_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_ABC_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace ABC {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The curves of a Curves object, of the first sample: the number of points of every curve, the positions, and the type
 *  (cubic, linear, variable order), whether the curves are periodic and the basis, as the object stores them.
 */
class GUCEF_ASSETPLUGIN_ABC_EXPORT_CPP CAbcCurvesReader
{
    public:

    CAbcCurvesReader( void );

    ~CAbcCurvesReader();

    bool Read( const CAbcArchive& archive, UInt32 object, CORE::CString& error );

    const GUCEF::vector< UInt32 >& GetPointCounts( void ) const;

    const GUCEF::vector< Float32 >& GetPositions( void ) const;

    /** "cubic", "linear" or "variable order" */
    CORE::CString GetTypeName( void ) const;

    /** "bezier", "b-spline", "catmull-rom", "hermite", "power" or "none" */
    CORE::CString GetBasisName( void ) const;

    bool IsPeriodic( void ) const;

    UInt64 GetSampleCount( void ) const;

    private:

    CAbcCurvesReader( const CAbcCurvesReader& src );
    CAbcCurvesReader& operator=( const CAbcCurvesReader& src );

    GUCEF::vector< UInt32 > m_pointCounts;
    GUCEF::vector< Float32 > m_positions;
    UInt32 m_type;
    UInt32 m_basis;
    bool m_isPeriodic;
    UInt64 m_sampleCount;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ABC */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_ABC_CABCCURVESREADER_H ? */
