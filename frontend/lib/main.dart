import 'package:flutter/material.dart';

import 'data/flooda_data.dart';
import 'models/flooda_models.dart';
import 'screens/feature_screens.dart';
import 'services/native_bridge.dart';
import 'services/storage_service.dart';

void main() {
  runApp(const FloodaApp());
}

class FloodaApp extends StatefulWidget {
  const FloodaApp({super.key});

  @override
  State<FloodaApp> createState() => _FloodaAppState();
}

class _FloodaAppState extends State<FloodaApp> {
  ThemeMode _themeMode = ThemeMode.system;

  void _toggleTheme() {
    setState(() {
      _themeMode = _themeMode == ThemeMode.dark
          ? ThemeMode.light
          : ThemeMode.dark;
    });
  }

  @override
  Widget build(BuildContext context) {
    return MaterialApp(
      title: 'Flooda',
      debugShowCheckedModeBanner: false,
      themeMode: _themeMode,
      theme: ThemeData(
        useMaterial3: true,
        colorSchemeSeed: const Color(0xFF00796B),
        scaffoldBackgroundColor: const Color(0xFFF4F8FF),
        appBarTheme: const AppBarTheme(
          backgroundColor: Color(0xFF1565C0),
          foregroundColor: Colors.white,
          elevation: 0,
        ),
      ),
      darkTheme: ThemeData(
        useMaterial3: true,
        brightness: Brightness.dark,
        colorSchemeSeed: const Color(0xFF00897B),
      ),
      home: WelcomeScreen(onToggleTheme: _toggleTheme),
    );
  }
}

class WelcomeScreen extends StatelessWidget {
  final VoidCallback onToggleTheme;
  const WelcomeScreen({super.key, required this.onToggleTheme});

  @override
  Widget build(BuildContext context) {
    return Scaffold(
      body: SafeArea(
        child: Padding(
          padding: const EdgeInsets.all(20),
          child: Column(
            children: [
              Container(
                width: double.infinity,
                padding: const EdgeInsets.symmetric(
                  vertical: 36,
                  horizontal: 20,
                ),
                decoration: BoxDecoration(
                  gradient: const LinearGradient(
                    colors: [Color(0xFF0D47A1), Color(0xFF2196F3)],
                    begin: Alignment.topLeft,
                    end: Alignment.bottomRight,
                  ),
                  borderRadius: BorderRadius.circular(28),
                ),
                child: Column(
                  children: [
                    Container(
                      width: 76,
                      height: 76,
                      decoration: BoxDecoration(
                        color: Colors.white,
                        borderRadius: BorderRadius.circular(22),
                      ),
                      child: const Icon(
                        Icons.water_drop,
                        size: 42,
                        color: Color(0xFF1976D2),
                      ),
                    ),
                    const SizedBox(height: 14),
                    const Text(
                      'FLOODA',
                      style: TextStyle(
                        fontSize: 30,
                        fontWeight: FontWeight.bold,
                        color: Colors.white,
                        letterSpacing: 1.5,
                      ),
                    ),
                    const SizedBox(height: 4),
                    const Text(
                      'Disaster Management • Flood Preparation',
                      style: TextStyle(color: Colors.white70, fontSize: 13),
                    ),
                  ],
                ),
              ),
              const SizedBox(height: 18),
              Card(
                child: Padding(
                  padding: const EdgeInsets.all(18),
                  child: Column(
                    children: [
                      Chip(
                        label: const Text(
                          'COLLEGE PROJECT EDITION',
                          style: TextStyle(
                            fontWeight: FontWeight.bold,
                            color: Color(0xFF1976D2),
                          ),
                        ),
                        backgroundColor: const Color(0xFFE3F2FD),
                      ),
                      const SizedBox(height: 10),
                      const Text(
                        'BALAGOWTHAM G',
                        style: TextStyle(
                          fontSize: 17,
                          fontWeight: FontWeight.bold,
                        ),
                      ),
                      const SizedBox(height: 4),
                      Text(
                        'Register No: 2526J0818  •  IT - II A',
                        style: TextStyle(color: Colors.grey.shade600),
                      ),
                    ],
                  ),
                ),
              ),
              const Spacer(),
              SizedBox(
                width: double.infinity,
                height: 54,
                child: FilledButton.icon(
                  onPressed: () {
                    Navigator.pushReplacement(
                      context,
                      MaterialPageRoute(
                        builder: (_) =>
                            FloodaHomeShell(onToggleTheme: onToggleTheme),
                      ),
                    );
                  },
                  icon: const Icon(Icons.arrow_forward),
                  label: const Text(
                    'Open Flooda Dashboard',
                    style: TextStyle(fontSize: 16),
                  ),
                ),
              ),
            ],
          ),
        ),
      ),
    );
  }
}

class FloodaHomeShell extends StatefulWidget {
  final VoidCallback onToggleTheme;
  const FloodaHomeShell({super.key, required this.onToggleTheme});

  @override
  State<FloodaHomeShell> createState() => _FloodaHomeShellState();
}

class _FloodaHomeShellState extends State<FloodaHomeShell> {
  int _navIndex = 0;
  int _guidanceFilter = 0; // 0=All, 1=Before, 2=During, 3=After

  final List<SafetyTip> _tips = FloodaData.createSafetyTips();
  final List<ChecklistItem> _checklist = FloodaData.createChecklist();
  final List<EmergencyContact> _contacts = FloodaData.createContacts();
  final List<QuizQuestion> _quiz = FloodaData.createQuizQuestions();
  FamilyPlan _familyPlan = FamilyPlan();
  int _lastQuiz = -1;
  int _bestQuiz = -1;

  @override
  void initState() {
    super.initState();
    _loadAll();
  }

  Future<void> _loadAll() async {
    await StorageService.loadChecklist(_checklist);
    final (last, best) = await StorageService.loadQuizScores();
    final plan = await StorageService.loadFamilyPlan();
    if (mounted) {
      setState(() {
        _lastQuiz = last;
        _bestQuiz = best;
        _familyPlan = plan;
      });
    }
  }

  @override
  Widget build(BuildContext context) {
    const titles = [
      'Flooda',
      'Safety Guidance',
      'Prep Checklist',
      'Flood Safety Quiz',
      'Indian Helplines',
    ];

    return Scaffold(
      appBar: AppBar(
        title: Text(titles[_navIndex]),
        actions: [
          IconButton(
            icon: const Icon(Icons.brightness_6_outlined),
            tooltip: 'Toggle Light/Dark Mode',
            onPressed: widget.onToggleTheme,
          ),
          IconButton(
            icon: const Icon(Icons.search),
            onPressed: () => Navigator.push(
              context,
              MaterialPageRoute(builder: (_) => SearchScreen(tips: _tips)),
            ),
          ),
          IconButton(
            icon: const Icon(Icons.info_outline),
            onPressed: () => Navigator.push(
              context,
              MaterialPageRoute(
                builder: (_) => AboutScreen(
                  onResetData: () {
                    setState(() {
                      for (final item in _checklist) {
                        item.completed = false;
                      }
                      _lastQuiz = -1;
                      _bestQuiz = -1;
                      _familyPlan = FamilyPlan();
                    });
                  },
                ),
              ),
            ),
          ),
        ],
      ),
      body: IndexedStack(
        index: _navIndex,
        children: [
          _buildDashboard(),
          _buildGuidance(),
          _buildChecklist(),
          QuizView(
            questions: _quiz,
            bestScore: _bestQuiz,
            onCompleted: (last, best) async {
              await StorageService.saveQuizScores(last, best);
              setState(() {
                _lastQuiz = last;
                _bestQuiz = best;
              });
            },
          ),
          ContactsView(contacts: _contacts),
        ],
      ),
      floatingActionButton: _navIndex <= 2
          ? FloatingActionButton.extended(
              onPressed: () => Navigator.push(
                context,
                MaterialPageRoute(builder: (_) => const SosGeneratorScreen()),
              ),
              backgroundColor: const Color(0xFF0D47A1),
              foregroundColor: Colors.white,
              icon: const Icon(Icons.sos),
              label: const Text('SOS'),
            )
          : null,
      bottomNavigationBar: NavigationBar(
        selectedIndex: _navIndex,
        onDestinationSelected: (i) => setState(() => _navIndex = i),
        destinations: const [
          NavigationDestination(
            icon: Icon(Icons.home_outlined),
            selectedIcon: Icon(Icons.home),
            label: 'Home',
          ),
          NavigationDestination(
            icon: Icon(Icons.menu_book_outlined),
            selectedIcon: Icon(Icons.menu_book),
            label: 'Guides',
          ),
          NavigationDestination(
            icon: Icon(Icons.checklist_outlined),
            selectedIcon: Icon(Icons.checklist),
            label: 'Tasks',
          ),
          NavigationDestination(
            icon: Icon(Icons.quiz_outlined),
            selectedIcon: Icon(Icons.quiz),
            label: 'Quiz',
          ),
          NavigationDestination(
            icon: Icon(Icons.emergency_outlined),
            selectedIcon: Icon(Icons.emergency),
            label: 'SOS',
          ),
        ],
      ),
    );
  }

  Widget _buildDashboard() {
    final done = _checklist.where((e) => e.completed).length;
    final total = _checklist.length;
    final pctVal = NativeBridge.calcReadinessPct(done, total);
    final pct = pctVal / 100.0;
    final col = pct >= 0.8
        ? Colors.green
        : (pct >= 0.45 ? Colors.orange : Colors.red);

    return ListView(
      padding: const EdgeInsets.all(16),
      children: [
        Card(
          child: Padding(
            padding: const EdgeInsets.all(16),
            child: Column(
              crossAxisAlignment: CrossAxisAlignment.start,
              children: [
                Row(
                  mainAxisAlignment: MainAxisAlignment.spaceBetween,
                  children: [
                    const Text(
                      'Family Flood Readiness',
                      style: TextStyle(
                        fontWeight: FontWeight.bold,
                        fontSize: 16,
                      ),
                    ),
                    Chip(
                      label: Text(
                        '${(pct * 100).toStringAsFixed(0)}%',
                        style: TextStyle(
                          color: col,
                          fontWeight: FontWeight.bold,
                        ),
                      ),
                    ),
                  ],
                ),
                const SizedBox(height: 8),
                ClipRRect(
                  borderRadius: BorderRadius.circular(8),
                  child: LinearProgressIndicator(
                    value: pct,
                    minHeight: 11,
                    color: col,
                    backgroundColor: const Color(0xFFE3F2FD),
                  ),
                ),
                const SizedBox(height: 8),
                Text(
                  '$done of $total tasks done  •  Quiz Last: ${_lastQuiz >= 0 ? "$_lastQuiz/${_quiz.length}" : "N/A"}  •  Best: ${_bestQuiz >= 0 ? "$_bestQuiz/${_quiz.length}" : "N/A"}',
                  style: TextStyle(color: Colors.grey.shade600, fontSize: 12.5),
                ),
              ],
            ),
          ),
        ),
        const SizedBox(height: 12),
        GridView.count(
          crossAxisCount: 2,
          shrinkWrap: true,
          physics: const NeverScrollableScrollPhysics(),
          crossAxisSpacing: 10,
          mainAxisSpacing: 10,
          childAspectRatio: 1.35,
          children: [
            _tile(
              'Safety Protocols',
              'Before / During / After',
              Icons.menu_book,
              Colors.blue,
              () => setState(() => _navIndex = 1),
            ),
            _tile(
              'Prep Checklist',
              '15 Auto-saved tasks',
              Icons.checklist,
              Colors.green,
              () => setState(() => _navIndex = 2),
            ),
            _tile(
              'Readiness Report',
              'Category breakdown',
              Icons.bar_chart,
              Colors.indigo,
              () => Navigator.push(
                context,
                MaterialPageRoute(
                  builder: (_) => AnalyticsScreen(checklist: _checklist),
                ),
              ),
            ),
            _tile(
              'Flood Risk Check',
              'Indicative self-check',
              Icons.shield_outlined,
              Colors.orange,
              () => Navigator.push(
                context,
                MaterialPageRoute(builder: (_) => const RiskAssessmentScreen()),
              ),
            ),
            _tile(
              'One-Touch SOS',
              'Copy emergency SMS',
              Icons.sos,
              Colors.red,
              () => Navigator.push(
                context,
                MaterialPageRoute(builder: (_) => const SosGeneratorScreen()),
              ),
            ),
            _tile(
              'Supply Calculator',
              'Water, food & gear',
              Icons.calculate_outlined,
              Colors.teal,
              () => Navigator.push(
                context,
                MaterialPageRoute(
                  builder: (_) => const SupplyCalculatorScreen(),
                ),
              ),
            ),
            _tile(
              'Family Safety Plan',
              'Contacts & shelter',
              Icons.family_restroom,
              Colors.blue,
              () => Navigator.push(
                context,
                MaterialPageRoute(
                  builder: (_) => FamilyPlanScreen(plan: _familyPlan),
                ),
              ),
            ),
            _tile(
              'Water Danger',
              'Visual depth warnings',
              Icons.waves,
              Colors.lightBlue,
              () => Navigator.push(
                context,
                MaterialPageRoute(builder: (_) => const WaterDangerScreen()),
              ),
            ),
            _tile(
              'Decision Helper',
              'Situation guidance',
              Icons.assistant,
              Colors.deepPurple,
              () => Navigator.push(
                context,
                MaterialPageRoute(
                  builder: (_) => const DecisionAssistantScreen(),
                ),
              ),
            ),
            _tile(
              'About Project',
              'BALAGOWTHAM G',
              Icons.person_outline,
              Colors.blueGrey,
              () => Navigator.push(
                context,
                MaterialPageRoute(
                  builder: (_) => AboutScreen(
                    onResetData: () {
                      setState(() {
                        for (final item in _checklist) {
                          item.completed = false;
                        }
                        _lastQuiz = -1;
                        _bestQuiz = -1;
                        _familyPlan = FamilyPlan();
                      });
                    },
                  ),
                ),
              ),
            ),
          ],
        ),
        const SizedBox(height: 64),
      ],
    );
  }

  Widget _tile(
    String title,
    String sub,
    IconData icon,
    Color color,
    VoidCallback onTap,
  ) {
    return Card(
      child: InkWell(
        borderRadius: BorderRadius.circular(12),
        onTap: onTap,
        child: Padding(
          padding: const EdgeInsets.all(12),
          child: Column(
            crossAxisAlignment: CrossAxisAlignment.start,
            mainAxisAlignment: MainAxisAlignment.center,
            children: [
              Icon(icon, color: color, size: 26),
              const SizedBox(height: 8),
              Text(
                title,
                style: const TextStyle(
                  fontWeight: FontWeight.bold,
                  fontSize: 13.5,
                ),
                maxLines: 1,
                overflow: TextOverflow.ellipsis,
              ),
              Text(
                sub,
                style: TextStyle(color: Colors.grey.shade600, fontSize: 11.5),
                maxLines: 1,
                overflow: TextOverflow.ellipsis,
              ),
            ],
          ),
        ),
      ),
    );
  }

  Widget _buildGuidance() {
    final filtered = _tips.where((t) {
      if (_guidanceFilter == 1) return t.phase == FloodPhase.before;
      if (_guidanceFilter == 2) return t.phase == FloodPhase.during;
      if (_guidanceFilter == 3) return t.phase == FloodPhase.after;
      return true;
    }).toList();

    return Column(
      children: [
        Padding(
          padding: const EdgeInsets.fromLTRB(16, 12, 16, 4),
          child: SegmentedButton<int>(
            segments: const [
              ButtonSegment(value: 0, label: Text('All')),
              ButtonSegment(value: 1, label: Text('Before')),
              ButtonSegment(value: 2, label: Text('During')),
              ButtonSegment(value: 3, label: Text('After')),
            ],
            selected: {_guidanceFilter},
            onSelectionChanged: (s) =>
                setState(() => _guidanceFilter = s.first),
          ),
        ),
        Expanded(
          child: ListView.builder(
            padding: const EdgeInsets.all(16),
            itemCount: filtered.length,
            itemBuilder: (context, i) {
              final t = filtered[i];
              return Card(
                margin: const EdgeInsets.only(bottom: 12),
                child: Padding(
                  padding: const EdgeInsets.all(14),
                  child: Column(
                    crossAxisAlignment: CrossAxisAlignment.start,
                    children: [
                      Text(
                        '${t.phase.name.toUpperCase()} • ${t.category}',
                        style: const TextStyle(
                          fontWeight: FontWeight.bold,
                          fontSize: 12,
                          color: Color(0xFF1976D2),
                        ),
                      ),
                      const SizedBox(height: 4),
                      Text(
                        t.title,
                        style: const TextStyle(
                          fontWeight: FontWeight.bold,
                          fontSize: 15,
                        ),
                      ),
                      const SizedBox(height: 6),
                      Text(
                        t.guidance,
                        style: TextStyle(color: Colors.grey.shade700),
                      ),
                      const SizedBox(height: 8),
                      Container(
                        padding: const EdgeInsets.all(10),
                        decoration: BoxDecoration(
                          color: const Color(0xFFE3F2FD),
                          borderRadius: BorderRadius.circular(10),
                        ),
                        child: Text(
                          'Example: ${t.practicalExample}',
                          style: const TextStyle(
                            color: Color(0xFF0D47A1),
                            fontSize: 13,
                          ),
                        ),
                      ),
                    ],
                  ),
                ),
              );
            },
          ),
        ),
      ],
    );
  }

  Widget _buildChecklist() {
    final done = _checklist.where((e) => e.completed).length;
    return Column(
      children: [
        Padding(
          padding: const EdgeInsets.fromLTRB(16, 12, 16, 4),
          child: Row(
            children: [
              Expanded(
                child: FilledButton.tonal(
                  onPressed: () async {
                    for (final item in _checklist) {
                      item.completed = true;
                    }
                    await StorageService.saveChecklist(_checklist);
                    setState(() {});
                  },
                  child: Text('Mark All ($done/${_checklist.length})'),
                ),
              ),
              const SizedBox(width: 10),
              OutlinedButton(
                onPressed: () async {
                  for (final item in _checklist) {
                    item.completed = false;
                  }
                  await StorageService.saveChecklist(_checklist);
                  setState(() {});
                },
                child: const Text('Reset'),
              ),
            ],
          ),
        ),
        Expanded(
          child: ListView.builder(
            padding: const EdgeInsets.all(16),
            itemCount: _checklist.length,
            itemBuilder: (context, i) {
              final item = _checklist[i];
              return Card(
                margin: const EdgeInsets.only(bottom: 8),
                child: CheckboxListTile(
                  value: item.completed,
                  title: Text(
                    item.task,
                    style: const TextStyle(
                      fontSize: 14,
                      fontWeight: FontWeight.w600,
                    ),
                  ),
                  subtitle: Text('${item.category} • ${item.priority}'),
                  onChanged: (v) async {
                    item.completed = v ?? false;
                    await StorageService.saveChecklist(_checklist);
                    setState(() {});
                  },
                ),
              );
            },
          ),
        ),
      ],
    );
  }
}
