/*
 *  pluginglueOGRENEXT: Support library of the OgreNext plugin set: OgreNext Root setup, log, plugin loading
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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSUBSURFACEKERNELS_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSUBSURFACEKERNELS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATERIAL_CSUBSURFACEPROFILE_H
#include "gucefMATERIAL_CSubsurfaceProfile.h"
#define GUCEF_MATERIAL_CSUBSURFACEPROFILE_H
#endif /* GUCEF_MATERIAL_CSUBSURFACEPROFILE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#include "pluginglueOGRENEXT_macros.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The kernels of the subsurface profiles of the materials (MATERIAL::CSubsurfaceProfile::BuildSeparableKernel()) for the blur of COgreNextSubsurface. A profile
 *  has a slot, and profiles with the same values share it. The materials keep the number of their slot in the parameter buffer
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextSubsurfaceKernels
{
    public:

    static const UInt32 MaxProfiles = 8;
    static const UInt32 SampleCount = 13;

    COgreNextSubsurfaceKernels( void );

    ~COgreNextSubsurfaceKernels();

    /** The slot of a profile from 1 on; it gets one when it is new. 0 without a free one: the material is lit without the blur */
    UInt32 GetSlot( const MATERIAL::CSubsurfaceProfile& profile );

    UInt32 GetProfileCount( void ) const;

    /** MaxProfiles times SampleCount values of 4: the weights of the three colours and the offset in metres. The first sample is the centre */
    const Float32* GetValues( void ) const;

    private:

    COgreNextSubsurfaceKernels( const COgreNextSubsurfaceKernels& src );              /**< not implemented */
    COgreNextSubsurfaceKernels& operator=( const COgreNextSubsurfaceKernels& src );   /**< not implemented */

    private:

    GUCEF::vector< MATERIAL::CSubsurfaceProfile > m_profiles;
    Float32 m_values[ MaxProfiles * SampleCount * 4 ];
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSUBSURFACEKERNELS_H ? */
