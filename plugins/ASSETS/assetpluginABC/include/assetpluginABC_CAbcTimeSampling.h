/*
 *  assetpluginABC: CAbcTimeSampling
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

#ifndef GUCEF_ASSETPLUGIN_ABC_CABCTIMESAMPLING_H
#define GUCEF_ASSETPLUGIN_ABC_CABCTIMESAMPLING_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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
 *  The times of the samples of a property: the stored times, and for a cyclic sampling the time one cycle lasts. Uniform
 *  sampling is the cyclic case with one stored time. Acyclic sampling stores the time of every sample. Times are seconds.
 */
class GUCEF_ASSETPLUGIN_ABC_EXPORT_CPP CAbcTimeSampling
{
    public:

    CAbcTimeSampling( void );

    ~CAbcTimeSampling();

    void Set( const GUCEF::vector< Float64 >& storedTimes, Float64 timePerCycle, bool isAcyclic, UInt32 maxSampleCount );

    /** The time of a sample; for an acyclic sampling the time of the last stored sample past the stored ones */
    Float64 GetSampleTime( UInt64 sampleIndex ) const;

    bool IsAcyclic( void ) const;

    /** Whether a sample time follows from the cycle (one stored time and a cycle time) */
    bool IsUniform( void ) const;

    Float64 GetTimePerCycle( void ) const;

    UInt32 GetStoredTimeCount( void ) const;

    /** The number of samples the writer recorded at most under this sampling */
    UInt32 GetMaxSampleCount( void ) const;

    /**
     *  Reads the sampling table of an archive: per sampling a 32 bit maximum sample count, the 64 bit float time of a cycle, a
     *  32 bit count of stored times and those times. False for a table that is damaged, 'error' says how.
     */
    static bool ParseTable( const GUCEF::vector< UInt8 >& bytes, GUCEF::vector< CAbcTimeSampling >& samplings, CORE::CString& error );

    private:

    GUCEF::vector< Float64 > m_times;
    Float64 m_timePerCycle;
    bool m_isAcyclic;
    UInt32 m_maxSampleCount;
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

#endif /* GUCEF_ASSETPLUGIN_ABC_CABCTIMESAMPLING_H ? */
