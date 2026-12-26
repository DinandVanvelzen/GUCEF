/*
 *  gucefDRN_FuzzApp: GUCEF fuzz test application for the DRN module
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

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNMESSAGETARGET_H
#define GUCEF_DRN_FUZZAPP_FUZZDRNMESSAGETARGET_H

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNTARGET_H
#include "FuzzDRNTarget.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNTARGET_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNTARGET_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNWORLD_H
#include "FuzzDRNWorld.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNWORLD_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNWORLD_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNMESSAGELINE_H
#include "FuzzDRNMessageLine.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNMESSAGELINE_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNMESSAGELINE_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNOUTPUT_H
#include "FuzzDRNOutput.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNOUTPUT_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNOUTPUT_H ? */

/*-------------------------------------------------------------------------*/

namespace DRNFUZZ {

using namespace GUCEF;

/**
 *  Messages of some classes, sent over the link of a member to a host or the other way round in a running session,
 *  after authentication. A new kind of message is a line in the table the target is made with
 */
class CFuzzDRNMessageTarget : public CFuzzDRNTarget
{
    public:

    /** Messages of a kind that a world does not send by itself, for the first inputs */
    typedef void (*TSampleMaker)( TFuzzDRNMessageRecordVector& records );

    CFuzzDRNMessageTarget( const char* name, const char* description, CFuzzDRNWorld::TKind worldKind,
                           const SFuzzDRNMessageLine* lines, UInt32 lineCount, TSampleMaker sampleMaker = GUCEF_NULL );
    virtual ~CFuzzDRNMessageTarget();

    virtual void Run( const UInt8* data, UInt32 size ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void MakeSeeds( CFuzzDRNSeedWriter& seeds ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void Release( void ) GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  How many inputs one world takes while they leave its members and links as they were. With 1, the default, every
     *  input runs on a fresh world and takes the same path every time; more is faster, and a failure may then need the
     *  inputs before it
     */
    static void SetInputsPerWorld( UInt32 count );

    private:

    UInt32 FindLine( const CFuzzDRNMessageRecord& record ) const;
    void Append( CFuzzDRNOutput& output, const CFuzzDRNMessageRecord& record, UInt32 line ) const;

    CFuzzDRNWorld::TKind m_worldKind;
    const SFuzzDRNMessageLine* m_lines;
    UInt32 m_lineCount;
    TSampleMaker m_sampleMaker;
    CFuzzDRNWorld* m_world;
    UInt32 m_inputsOfWorld;
};

}; /* namespace DRNFUZZ */

#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNMESSAGETARGET_H ? */
