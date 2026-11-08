// Plays a PCSX2 input recording (.p2m2) without the menus: loaded with
// LD_PRELOAD into pcsx2-qt v2.9.162, it waits for the game to run, then does
// what Tools > Input Recording > Play does (MainWindow.cpp,
// onInputRecPlayActionTriggered): g_InputRecording.play(path) on the CPU
// thread. PCSX2 has no command-line option for it (verified, v2.9.162's
// -help).
//
//   RLH_P2M2=path/to/run.p2m2 LD_PRELOAD=.../play_preload.so pcsx2-qt ...
//
// The functions are found by their offsets in pcsx2-qt's symbol table (the
// binary isn't stripped, but they aren't exported): RLH_P2M2_SYMS holds
// "play run_on_cpu has_vm g_InputRecording", hex offsets
// from `nm` (replay_p2m2.py works them out). Built for that one binary.
#include <cstdio>
#include <cstdlib>
#include <functional>
#include <link.h>
#include <string>
#include <thread>
#include <chrono>
#include <unistd.h>

namespace {

using PlayFn = bool (*)(void* self, const std::string& path);
using RunOnCpuFn = void (*)(std::function<void()> fn, bool block);
using HasVmFn = bool (*)();

uintptr_t exe_base()
{
	uintptr_t base = 0;
	dl_iterate_phdr([](dl_phdr_info* info, size_t, void* out) {
		*static_cast<uintptr_t*>(out) = info->dlpi_addr;  // the first is the program
		return 1;
	}, &base);
	return base;
}

void run(std::string path, unsigned long play, unsigned long run_on_cpu, unsigned long has_vm,
	unsigned long recording)
{
	const uintptr_t base = exe_base();
	auto play_fn = reinterpret_cast<PlayFn>(base + play);
	auto run_fn = reinterpret_cast<RunOnCpuFn>(base + run_on_cpu);
	auto has_vm_fn = reinterpret_cast<HasVmFn>(base + has_vm);
	void* self = reinterpret_cast<void*>(base + recording);

	while (!has_vm_fn())
		std::this_thread::sleep_for(std::chrono::milliseconds(200));
	// The boot has to be under way before a state loads over it.
	std::this_thread::sleep_for(std::chrono::seconds(3));
	run_fn([self, play_fn, path]() {
		const bool ok = play_fn(self, path);
		std::fprintf(stderr, "[replay_p2m2] play(%s): %s\n", path.c_str(), ok ? "replaying" : "FAILED");
	}, false);
}

__attribute__((constructor)) void start()
{
	const char* path = std::getenv("RLH_P2M2");
	const char* syms = std::getenv("RLH_P2M2_SYMS");
	if (!path || !syms)
		return;
	// Only in pcsx2-qt itself, not in tools it starts.
	char exe[4096];
	const ssize_t n = readlink("/proc/self/exe", exe, sizeof(exe) - 1);
	if (n <= 0)
		return;
	exe[n] = 0;
	if (!std::string(exe).ends_with("/pcsx2-qt"))
		return;
	unsigned long play, run_on_cpu, has_vm, recording;
	if (std::sscanf(syms, "%lx %lx %lx %lx", &play, &run_on_cpu, &has_vm, &recording) != 4)
	{
		std::fprintf(stderr, "[replay_p2m2] RLH_P2M2_SYMS: four hex offsets\n");
		return;
	}
	std::thread(run, std::string(path), play, run_on_cpu, has_vm, recording).detach();
}

}  // namespace
