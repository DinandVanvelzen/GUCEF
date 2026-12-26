/*
 *  assetpluginUNREAL: The values of a Niagara parameter store (FNiagaraParameterStore) as read from the properties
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAPARAMETERSTORE_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAPARAMETERSTORE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_MACROS_H
#include "assetpluginUNREAL_macros.h"
#define GUCEF_ASSETPLUGIN_UNREAL_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A parameter store as the property reader gives it: the sorted variables with their offsets (SortedParameterOffsets),
 *  the bytes of the values (ParameterData) and the data interface objects (DataInterfaces). The offset of a data
 *  interface variable is its index in the data interfaces, that of any other variable the place of its value in the
 *  bytes. Stores of the rapid iteration parameters of a script hold the inputs of its modules as
 *  "Constants.<emitter>.<function>.<input>", the instance store of a system the user parameters as "User.<name>".
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealNiagaraParameterStore
{
    public:

    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SParameter
    {
        public:

        CORE::CString name;
        CORE::CString typeName;         /**< NiagaraFloat, Vector3f, LinearColor, NiagaraDataInterfaceCurve, ... */
        Int32 offset;
        Int32 dataInterface;            /**< the export index of the data interface object, -1 when it is not one */

        SParameter( void );
    };
    typedef GUCEF::vector< SParameter > TParameterVector;

    CUnrealNiagaraParameterStore( void );

    /** Adds the variables of the store node (the property of type NiagaraParameterStore); false when it has none */
    bool Read( const CORE::CDataNode& store );

    const TParameterVector& GetParameters( void ) const;

    const SParameter* Find( const CORE::CString& name ) const;

    /**
     *  The value of the variable as 'count' floats (an int32 or a bool as one float, a bool as 0 or 1); false when the
     *  variable is absent or its bytes are not in the store
     */
    bool GetFloats( const CORE::CString& name, UInt32 count, Float32* values ) const;

    /** The number of float components of a value type: 1 for floats, ints, bools and enums, 0 for other types */
    static UInt32 GetComponentCount( const CORE::CString& typeName );

    /** The floats of an array property: its elements, or its packed bytes */
    static bool GetFloatArray( const CORE::CDataNode* array, GUCEF::vector< Float32 >& values );

    private:

    struct SStore
    {
        GUCEF::vector< UInt8 > bytes;
        GUCEF::vector< Int32 > dataInterfaces;
    };

    TParameterVector m_parameters;
    GUCEF::vector< UInt32 > m_storeOfParameter;
    GUCEF::vector< SStore > m_stores;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAPARAMETERSTORE_H ? */
