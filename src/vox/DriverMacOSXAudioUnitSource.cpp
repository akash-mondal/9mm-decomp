#include "vox/DriverMacOSXAudioUnitSource.h"
#include "functions.h"
#include "globals.h"
#include "vox/DriverCallbackSourceInterface.h"
#include "vox/DriverMacOSXAudioUnit.h"
#include <cstdio>
#include <cstring>
#include <new>


void vox::DriverMacOSXAudioUnitSource::PrintDebug()
{
}

vox::DriverMacOSXAudioUnitSource::~DriverMacOSXAudioUnitSource()
{
}

vox::DriverMacOSXAudioUnitSource::DriverMacOSXAudioUnitSource(void *data, void *data2, unsigned int value)
    : vox::DriverCallbackSourceInterface(data, data2, value)
{
    vox::DriverCallbackSourceInterface::Init();
}


void vox::DriverMacOSXAudioUnit::RampOut()
{
    m_unk_A0 = 1;
}

void vox::DriverMacOSXAudioUnit::PrintDebug()
{
}

vox::DriverMacOSXAudioUnit::~DriverMacOSXAudioUnit() throw()
{
    vox::DriverMacOSXAudioUnit::Shutdown();
    m_mutex.Lock();
    if (reinterpret_cast<void *>(m_unk_80)) {
        VoxFree(reinterpret_cast<void *>(m_unk_80));
    }
    m_mutex.Unlock();
}

vox::DriverMacOSXAudioUnit::DriverMacOSXAudioUnit()
{
    m_unk_80 = 0;
    m_unk_84 = 0;
    m_unk_88 = 0;
    m_unk_8C = 0;
    m_unk_8E = 0;
    m_unk_94 = 0;
    m_unk_95 = 0;
    m_unk_96 = 0;
    m_unk_98 = 0;
    m_unk_9C = 0.0f;
    m_unk_A0 = 0;
    m_unk_A1 = 0;
    vox::DriverMacOSXAudioUnit::Init(0);
}

// 9mm decompilation (CoreAudio driver)


extern "C" {
struct AudioComponentDescription {
    unsigned int componentType;
    unsigned int componentSubType;
    unsigned int componentManufacturer;
    unsigned int componentFlags;
    unsigned int componentFlagsMask;
};
struct AudioStreamBasicDescription {
    double mSampleRate;
    unsigned int mFormatID;
    unsigned int mFormatFlags;
    unsigned int mBytesPerPacket;
    unsigned int mFramesPerPacket;
    unsigned int mBytesPerFrame;
    unsigned int mChannelsPerFrame;
    unsigned int mBitsPerChannel;
    unsigned int mReserved;
};
struct AURenderCallbackStruct {
    bool (*inputProc)(void *, unsigned long *, const AudioTimeStamp *, unsigned long, unsigned long, AudioBufferList *);
    void *inputProcRefCon;
};
struct AudioBuffer {
    unsigned int mNumberChannels;
    unsigned int mDataByteSize;
    void *mData;
};
struct AudioBufferListLayout {
    unsigned int mNumberBuffers;
    AudioBuffer mBuffers[1];
};
void *AudioComponentFindNext(void *, const AudioComponentDescription *);
int AudioComponentInstanceNew(void *, int *);
int AudioComponentInstanceDispose(int);
int AudioUnitSetProperty(int, unsigned int, unsigned int, unsigned int, const void *, unsigned int);
int AudioUnitGetProperty(int, unsigned int, unsigned int, unsigned int, void *, unsigned int *);
int AudioUnitInitialize(int);
int AudioUnitUninitialize(int);
int AudioOutputUnitStart(int);
int AudioOutputUnitStop(int);
}

namespace vox { struct _VoxAudioUnitNewTag {}; }
inline void *operator new(size_t size, vox::VoxMemHint hint, vox::_VoxAudioUnitNewTag)
{
    return VoxAlloc(size, hint);
}
inline void operator delete(void *ptr, vox::VoxMemHint, vox::_VoxAudioUnitNewTag)
{
    VoxFree(ptr);
}

namespace vox {

DriverMacOSXAudioUnit *CreateDriver()
{
    return new (static_cast<VoxMemHint>(0), _VoxAudioUnitNewTag()) DriverMacOSXAudioUnit();
}

bool DriverMacOSXAudioUnit::playbackCallback(void *inRefCon, unsigned long *, const AudioTimeStamp *, unsigned long, unsigned long, AudioBufferList *ioData)
{
    AudioBufferListLayout *list = reinterpret_cast<AudioBufferListLayout *>(ioData);
    DriverMacOSXAudioUnit *self = static_cast<DriverMacOSXAudioUnit *>(inRefCon);
    if (!self)
        return false;
    for (unsigned int i = 0; i < list->mNumberBuffers; ++i) {
        self->FillBuffer(static_cast<short *>(list->mBuffers[i].mData), static_cast<int>(list->mBuffers[i].mDataByteSize >> 2));
    }
    return false;
}

void DriverMacOSXAudioUnit::FillBuffer(short *buffer, int frames)
{
    if (!m_unk_94) {
        std::memset(buffer, 0, static_cast<size_t>(frames * 4));
        return;
    }
    DriverCallbackInterface::FillBuffer(buffer, frames);
    if (m_unk_A1) {
        m_unk_A1 = false;
        m_unk_A0 = false;
        for (int i = 0; i < frames * 2; i += 2) {
            int scale = i >> 1;
            buffer[i] = static_cast<short>((buffer[i] * scale) / frames);
            buffer[i + 1] = static_cast<short>((buffer[i + 1] * scale) / frames);
        }
    } else if (m_unk_A0) {
        m_unk_A0 = false;
        for (int i = 0; i < frames * 2; i += 2) {
            int scale = frames - (i >> 1);
            buffer[i] = static_cast<short>((buffer[i] * scale) / frames);
            buffer[i + 1] = static_cast<short>((buffer[i + 1] * scale) / frames);
        }
    }
}

void DriverMacOSXAudioUnit::DestroyDriverSource(DriverSourceInterface *source)
{
    m_mutex.Lock();
    if (source) {
        for (std::list<DriverCallbackSourceInterface *, SAllocator<DriverCallbackSourceInterface *> >::iterator it = m_unk_38.begin();
             it != m_unk_38.end(); it++) {
            if (source == *it) {
                m_unk_38.erase(it);
                break;
            }
        }
        source->~DriverSourceInterface();
        VoxFree(source);
    }
    m_mutex.Unlock();
}

DriverSourceInterface *DriverMacOSXAudioUnit::CreateDriverSource(void *a, void *b, int)
{
    m_mutex.Lock();
    DriverMacOSXAudioUnitSource *source = 0;
    if (m_unk_30) {
        source = new (static_cast<VoxMemHint>(0), _VoxAudioUnitNewTag()) DriverMacOSXAudioUnitSource(a, b, m_unk_34);
        if (source) {
            m_unk_38.push_back(source);
            ++m_unk_34;
        }
    }
    m_mutex.Unlock();
    return source;
}

void DriverMacOSXAudioUnit::Suspend()
{
    m_unk_96 = true;
    m_mutex.Lock();
    if (m_unk_30 && m_unk_94) {
        int err = AudioOutputUnitStop(m_unk_90);
        m_unk_94 = false;
        if (err) {
            printf("[VOX W%d] %s:%d : Error in driver : %d\n", 1, "Suspend", 0x113, err);
        }
    }
    m_mutex.Unlock();
}

void DriverMacOSXAudioUnit::Resume()
{
    m_mutex.Lock();
    if (m_unk_30 && m_unk_98 <= 4) {
        int err = AudioOutputUnitStart(m_unk_90);
        if (err) {
            printf("[VOX W%d] %s:%d : Error in driver : %d\n", 1, "Resume", 0x121, err);
            ++m_unk_98;
            printf("[VOX W%d] Audio unit reactivation attempt no %d failed\n", 2, m_unk_98);
        } else {
            m_unk_A1 = true;
            m_unk_94 = true;
            m_unk_9C = 0.0f;
            m_mutex.Unlock();
            m_unk_96 = false;
            return;
        }
        if (m_unk_98 == 5) {
            printf("[VOX W%d] Audio unit reactivation failed, no further attemp will be done\n", 1, 0);
        }
        m_unk_9C = 0.0f;
    }
    m_mutex.Unlock();
    m_unk_96 = false;
}

void DriverMacOSXAudioUnit::Shutdown()
{
    m_unk_94 = false;
    m_mutex.Lock();
    if (m_unk_30) {
        m_unk_30 = false;
        int err = AudioOutputUnitStop(m_unk_90);
        if (err)
            printf("[VOX W%d] %s:%d : Error in driver : %d\n", 1, "Shutdown", 0xff, err);
        err = AudioUnitUninitialize(m_unk_90);
        if (err)
            printf("[VOX W%d] %s:%d : Error in driver : %d\n", 1, "Shutdown", 0x101, err);
        err = AudioComponentInstanceDispose(m_unk_90);
        if (err)
            printf("[VOX W%d] %s:%d : Error in driver : %d\n", 1, "Shutdown", 0x103, err);
    }
    m_mutex.Unlock();
}

void DriverMacOSXAudioUnit::_InitializeAudioUnit()
{
    if (m_unk_95)
        return;

    AudioComponentDescription desc;
    desc.componentType = 0x61756f75u;
    desc.componentSubType = 0x64656620u;
    desc.componentFlags = 0;
    desc.componentFlagsMask = 0;
    desc.componentManufacturer = 0x6170706cu;

    void *comp = AudioComponentFindNext(0, &desc);
    int err = AudioComponentInstanceNew(comp, &m_unk_90);
    if (err) {
        printf("[VOX W%d] %s:%d : Error in driver : %d\n", 1, "_InitializeAudioUnit", 0x9b, err);
        m_mutex.Unlock();
        return;
    }

    {
    AudioStreamBasicDescription fmt;
    fmt.mSampleRate = 44100.0;
    fmt.mFormatID = 0x6c70636du;
    fmt.mFormatFlags = 12;
    fmt.mFramesPerPacket = 1;
    fmt.mChannelsPerFrame = 2;
    fmt.mBitsPerChannel = 16;
    fmt.mBytesPerPacket = 4;
    fmt.mBytesPerFrame = 4;

    err = AudioUnitSetProperty(m_unk_90, 8, 1, 0, &fmt, sizeof(fmt));
    }
    if (err) {
        printf("[VOX W%d] %s:%d : Error in driver : %d\n", 1, "_InitializeAudioUnit", 0xba, err);
        err = AudioComponentInstanceDispose(m_unk_90);
        if (err)
            printf("[VOX W%d] %s:%d : Error in driver : %d\n", 1, "_InitializeAudioUnit", 0xd9, err);
        m_mutex.Unlock();
        return;
    }

    {
    AURenderCallbackStruct cb;
    cb.inputProc = &playbackCallback;
    cb.inputProcRefCon = this;
    err = AudioUnitSetProperty(m_unk_90, 0x17, 0, 0, &cb, sizeof(cb));
    }
    if (err) {
        printf("[VOX W%d] %s:%d : Error in driver : %d\n", 1, "_InitializeAudioUnit", 0xca, err);
        err = AudioComponentInstanceDispose(m_unk_90);
        if (err)
            printf("[VOX W%d] %s:%d : Error in driver : %d\n", 1, "_InitializeAudioUnit", 0xd9, err);
        m_mutex.Unlock();
        return;
    }

    err = AudioUnitInitialize(m_unk_90);
    if (err) {
        printf("[VOX W%d] %s:%d : Error in driver : %d\n", 1, "_InitializeAudioUnit", 0xd2, err);
        err = AudioComponentInstanceDispose(m_unk_90);
        if (err)
            printf("[VOX W%d] %s:%d : Error in driver : %d\n", 1, "_InitializeAudioUnit", 0xd9, err);
        m_mutex.Unlock();
        return;
    }

    err = AudioOutputUnitStart(m_unk_90);
    if (err) {
        printf("[VOX W%d] %s:%d : Error in driver : %d\n", 1, "_InitializeAudioUnit", 0xe1, err);
        err = AudioUnitUninitialize(m_unk_90);
        if (err)
            printf("[VOX W%d] %s:%d : Error in driver : %d\n", 1, "_InitializeAudioUnit", 0xe8, err);
        err = AudioComponentInstanceDispose(m_unk_90);
        if (err)
            printf("[VOX W%d] %s:%d : Error in driver : %d\n", 1, "_InitializeAudioUnit", 0xea, err);
        m_mutex.Unlock();
        return;
    }

    m_unk_30 = true;
    m_unk_95 = true;
    m_unk_94 = true;
}

void DriverMacOSXAudioUnit::Update(float dt)
{
    m_mutex.Lock();
    m_unk_9C += dt;
    if (m_unk_98 <= 4 && m_unk_9C > 1.0f) {
        if (!m_unk_95 && !m_unk_96) {
            _InitializeAudioUnit();
            if (!m_unk_95) {
                ++m_unk_98;
                printf("[VOX W%d] Audio unit reactivation attempt no %d failed\n", 2, m_unk_98);
                if (m_unk_98 == 5)
                    printf("[VOX W%d] Audio unit reactivation failed, no further attemp will be done\n", 1, 0);
            }
            m_unk_9C = 0.0f;
        } else if (m_unk_30 && !m_unk_96 && !m_unk_94) {
            int err = AudioOutputUnitStart(m_unk_90);
            if (err) {
                printf("[VOX W%d] %s:%d : Error in driver : %d\n", 1, "Update", 0x72, err);
            } else {
                m_unk_94 = true;
                m_unk_9C = 0.0f;
                m_mutex.Unlock();
                return;
            }
            ++m_unk_98;
            printf("[VOX W%d] Audio unit reactivation attempt no %d failed\n", 2, m_unk_98);
            if (m_unk_98 == 5)
                printf("[VOX W%d] Audio unit reactivation failed, no further attemp will be done\n", 1, 0);
            m_unk_9C = 0.0f;
        }
    }
    m_mutex.Unlock();
}

void DriverMacOSXAudioUnit::Init(void *param)
{
    m_mutex.Lock();
    DriverCallbackInterface::Init(param);
    DriverCallbackSourceInterface::SetDriverSampleRate(44100);
    SetDefaultParameter();
    _InitializeAudioUnit();
    unsigned int bufferFrames;
    unsigned int propSize = 4;
    AudioUnitGetProperty(m_unk_90, 0xe, 0, 0, &bufferFrames, &propSize);
    DriverCallbackSourceInterface::SetDriverCallbackPeriod(static_cast<float>(bufferFrames) / 44100.0f);
    m_mutex.Unlock();
}

}
