/*
 *  reads the parameters of a Unity volume component: the VolumeParameters of the render pipelines and the ParameterOverrides of Post Processing v2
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYVOLUMEPARAMETERS_H
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYVOLUMEPARAMETERS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_MACROS_H
#include "assetpluginUNITY_macros.h"
#define GUCEF_ASSETPLUGIN_UNITY_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_MACROS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYREFERENCE_H
#include "assetpluginUNITY_CUnityReference.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYREFERENCE_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYREFERENCE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNITY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Reads the parameters of a volume component (the body of a MonoBehaviour document of a volume profile). A parameter
 *  is a member that is a mapping with an override state and a value: {m_OverrideState: 1, m_Value: 0.5} in the volume
 *  profiles of the render pipelines (URP, HDRP), {overrideState: 1, value: 0.5} in Post Processing v2. The value is
 *  stored whether the parameter is overridden or not; a member that is a plain scalar is a parameter that is always
 *  overridden (the 'enabled' member of some components). The accessors give the default when a value is missing.
 */
class GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP CUnityVolumeParameters
{
    public:

    /** Whether the component holds the parameter, overridden or not */
    static bool Has( const CORE::CDataNode& component, const CORE::CString& name );

    /** Whether the parameter is overridden: the component takes its value, not that of the volumes below it */
    static bool IsOverridden( const CORE::CDataNode& component, const CORE::CString& name );

    /** Whether one of the parameters is overridden; 'names' ends with a NULL entry */
    static bool IsAnyOverridden( const CORE::CDataNode& component, const char* const* names );

    /** Whether the component is active (the member 'active', or the 'enabled' parameter of Post Processing v2) */
    static bool IsActive( const CORE::CDataNode& component );

    static Float32 GetFloat( const CORE::CDataNode& component, const CORE::CString& name, Float32 defaultValue );
    static Int32 GetInt( const CORE::CDataNode& component, const CORE::CString& name, Int32 defaultValue );
    static bool GetBool( const CORE::CDataNode& component, const CORE::CString& name, bool defaultValue );

    /** The components of a vector value ({x: 1, y: 2}), named by the characters of 'components'; false when the parameter has no mapping value */
    static bool GetVector( const CORE::CDataNode& component, const CORE::CString& name, const char* components, Float32* values );

    /** The red, green and blue of a colour value in linear space (the colour is serialised as the colour picker shows it, in sRGB); alpha is not read. False when the value is missing */
    static bool GetLinearColour( const CORE::CDataNode& component, const CORE::CString& name, Float32* rgb );

    /** The reference that is the value of the parameter (a texture, a cubemap); a null reference when there is none */
    static CUnityReference GetReference( const CORE::CDataNode& component, const CORE::CString& name );

    private:

    /** The node that holds the value of the parameter: the parameter mapping itself */
    static const CORE::CDataNode* FindParameter( const CORE::CDataNode& component, const CORE::CString& name );

    CUnityVolumeParameters( void );
    ~CUnityVolumeParameters();
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNITY */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYVOLUMEPARAMETERS_H ? */
