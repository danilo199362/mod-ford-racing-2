"""PC 2004 hierarchical model draw, after native distance selection."""
def draw151(relay91):
    # The event consumes {actor,detail,count}, returns an optional display
    # matrix and updates only the selected detail on this stack frame.
    relay91(0x77580,None,"""
        call 0x42f320
        cmp dword ptr [0x7b1000],0
        je done
        pushad
        mov edx,[ebp-0x24]
        movzx ecx,byte ptr [edx+0x11]
        push ecx
        push eax
        push dword ptr [ebp-0x30]
        push esp
        push 203
        call dword ptr [0x7b1000]
        add esp,8
        mov edx,[esp+4]
        add esp,12
        mov [esp+28],edx
        test eax,eax
        jz restore
        push eax
        call 0x436d60
        pop eax
        add eax,8
        mov [esp+16],eax
    restore:
        popad
    done:
        jmp 0x4384e1
    """)
    # The recursive body/wheel pass needs the same camera-space origin.
    # Preserve the original pointer for subsequent objects and views.
    relay91(0x77620,None,"""
        push edi
        mov edi,[ebp-0x30]
        add edi,8
        cmp edi,ebx
        pop edi
        je stock
        push dword ptr [0x697974]
        push eax
        mov eax,[ebx+64]
        push dword ptr [0x697850]
        mov [0x697850],eax
        mov eax,[ebx+68]
        push dword ptr [0x697854]
        mov [0x697854],eax
        mov eax,[ebx+72]
        push dword ptr [0x697858]
        mov [0x697858],eax
        mov eax,[esp+12]
        lea ecx,[ebx+0x40]
        mov [0x697974],ecx
        call 0x4386d0
        pop dword ptr [0x697858]
        pop dword ptr [0x697854]
        pop dword ptr [0x697850]
        add esp,4
        pop dword ptr [0x697974]
        jmp 0x438522
    stock:
        call 0x4386d0
        jmp 0x438522
    """)
