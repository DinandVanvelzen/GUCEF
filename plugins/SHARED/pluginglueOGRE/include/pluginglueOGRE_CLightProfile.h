/*
 *  pluginglueOGRE: a light profile (the cooked ".gupies" document): the relative intensity of a light by angle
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CLIGHTPROFILE_H
#define GUCEF_PLUGINGLUE_OGRE_CLIGHTPROFILE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_MACROS_H
#include "pluginglueOGRE_macros.h"
#define GUCEF_PLUGINGLUE_OGRE_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A light profile as the cooked document "<name>.gupies.<codec>" holds it (format "gupies", version 1: the members of
 *  AssetConverterLib's CAssetLightProfile, written by its Serialize()): the vertical angles in degrees from the light's
 *  forward axis (0 .. 180, ascending), the horizontal angles in degrees about that axis (0 .. 360, ascending; none or one:
 *  the profile is the same all around) and the relative intensities, vertical major per horizontal column. The intensity
 *  between the angles is linear in both angles; the horizontal angle wraps around (the last column and the first one a
 *  turn later close the circle); outside the vertical angles it is 0.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CLightProfile
{
    public:

    typedef GUCEF::vector< Float32 > TFloatVector;

    CLightProfile( void );

    /** Reads the document that CAssetLightProfile::Serialize() writes; false when it is no "gupies" document */
    bool Deserialize( const CORE::CDataNode& node );

    /** Whether the lists fit each other; the problem when not */
    bool IsValid( CORE::CString& problem ) const;

    /** The relative intensity at the angles in degrees */
    Float32 Evaluate( Float32 vertical, Float32 horizontal ) const;

    /** The number of horizontal columns: 1 when the profile is the same all around */
    UInt32 GetColumnCount( void ) const;

    /** Whether the intensity depends on the horizontal angle */
    bool IsSymmetric( void ) const;

    void SetName( const CORE::CString& name );
    const CORE::CString& GetName( void ) const;

    void SetVerticalAngles( const TFloatVector& angles );
    const TFloatVector& GetVerticalAngles( void ) const;

    void SetHorizontalAngles( const TFloatVector& angles );
    const TFloatVector& GetHorizontalAngles( void ) const;

    /** The intensities, vertical major per horizontal column */
    void SetIntensities( const TFloatVector& intensities );
    const TFloatVector& GetIntensities( void ) const;

    /** The intensity in candela of the relative intensity 1 */
    void SetMaxCandela( Float32 maxCandela );
    Float32 GetMaxCandela( void ) const;

    Float32 GetLumens( void ) const;

    Float32 GetMultiplier( void ) const;

    private:

    Float32 EvaluateColumn( UInt32 column, Float32 vertical ) const;

    CORE::CString m_name;
    CORE::CString m_source;
    TFloatVector m_verticalAngles;
    TFloatVector m_horizontalAngles;
    TFloatVector m_intensities;
    Float32 m_maxCandela;
    Float32 m_lumens;
    Float32 m_multiplier;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_CLIGHTPROFILE_H ? */
