/*
 *  gucefLIGHTBAKE: GUCEF module providing baked lighting: UV atlas generation, path traced lightmaps, light probes and reflection probes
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


#ifndef GUCEF_LIGHTBAKE_CBAKEDREFLECTIONPROBE_H
#define GUCEF_LIGHTBAKE_CBAKEDREFLECTIONPROBE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_IMAGE_CCUBEMAPPREFILTER_H
#include "gucefIMAGE_CCubemapPrefilter.h"
#define GUCEF_IMAGE_CCUBEMAPPREFILTER_H
#endif /* GUCEF_IMAGE_CCUBEMAPPREFILTER_H ? */

#ifndef GUCEF_LIGHTBAKE_MACROS_H
#include "gucefLIGHTBAKE_macros.h"
#define GUCEF_LIGHTBAKE_MACROS_H
#endif /* GUCEF_LIGHTBAKE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace LIGHTBAKE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CReflectionProbeBaker;

/**
 *  The environment seen from a position: a cube map with the mip chain of the specular prefilter. Mip 0 is the
 *  unfiltered radiance, mip m the radiance convolved with the GGX lobe of the roughness the convention assigns to
 *  that mip (see IMAGE::CCubemapPrefilter, which also describes the faces: 6 faces of size * size texels with 4 floats).
 */
class GUCEF_LIGHTBAKE_PUBLIC_CPP CBakedReflectionProbe
{
    public:

    CBakedReflectionProbe( void );

    const TVector3& GetPosition( void ) const                               { return m_position; }
    UInt32 GetSize( void ) const                                            { return m_size; }
    IMAGE::CCubemapPrefilter::TConvention GetConvention( void ) const       { return m_convention; }

    UInt32 GetMipCount( void ) const                                        { return (UInt32) m_levels.size(); }
    const IMAGE::CCubemapPrefilter::TLevel& GetMip( UInt32 mip ) const      { return m_levels[ mip ]; }

    private:

    friend class CReflectionProbeBaker;

    TVector3 m_position;
    UInt32 m_size;
    IMAGE::CCubemapPrefilter::TConvention m_convention;
    IMAGE::CCubemapPrefilter::TLevelVector m_levels;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace LIGHTBAKE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_LIGHTBAKE_CBAKEDREFLECTIONPROBE_H ? */
