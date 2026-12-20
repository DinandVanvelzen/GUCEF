# gucefAGENTIC

Agents that use language models and tools: an agent runs a conversation with a chat model, calls tools on its behalf and returns the answer. Includes HTTP chat model clients, a model gateway with a pool, sessions, agents offered as tools and tasks delegated to agents of another server.

## Main classes

`CIAgent`, `CToolLoopAgent`; `CIChatModel`, `CHttpChatModel` and its Anthropic, OpenAI compatible and llama.cpp implementations; `CModelGateway`; `CIAgentToolProvider`, `CMcpToolProvider`, `CAgentTool`; `CIAgentSessionStore`, `CFileAgentSessionStore`; `CDelegatedTasks`; `CAgentSpokenResponder`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefCOMCORE, gucefCOM, gucefWEB, gucefSPEECH.
- Used by: gucefChatHub; also test applications such as gucefAGENTIC_TestApp, gucefChatHub_TestApp, gucefMcpDevices_TestApp.
